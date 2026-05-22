#include <ncurses.h>

#include <cerrno>
#include <cctype>
#include <poll.h>
#include <string>
#include <vector>

#include "console/ResizeHandler.hpp"
#include "console/prompt.hpp"
#include "creature_list.hpp"


static const std::vector<std::string> ascii_art = {
    R"(  ___      _ _   _      _   _      __ _ _           )",
    R"( |_ _|_ _ (_) |_(_)__ _| |_(_)___ / _| (_)_ _  __ _ )",
    R"(  | || ' \| |  _| / _` |  _| / -_)  _| | | ' \/ _` |)",
    R"( |___|_||_|_|\__|_\__,_|\__|_\___|_| |_|_|_||_\__, |)",
    R"(                                              |___/ )"
};

/**
 * Prints the given content to the specified window.
 * @param win The window to print to.
 * @param width The width of the window.
 * @param content The content to print.
 */
static void printTo(WINDOW *win, int width, const std::vector<std::string> &content) {
    box(win, 0, 0);
    int row = 1;
    for (const auto &line : content) {
        mvwprintw(win, row++, 2, "%.*s", width, line.c_str());
    }
}

/**
 * Destroys the specified window and clears its pointer.
 * @param win A pointer to the window to destroy.
 */
static void destroyWindow(WINDOW **win) {
    if (*win != nullptr) {
        delwin(*win);
        *win = nullptr;
    }
}

/**
 * The main application class. 
 * Owns the windows, handles resizing, and manages the main loop.
 */
class App {
public:
    App();
    ~App();

    int run();

private:
    void destroyWindows();
    void createWindows();
    void initializeLayout();
    void drawOutput();
    void redrawMain();
    void redrawSidebar();
    void redrawInput();
    void redrawAll();
    void handleResize();
    void redrawInputCommand(const std::string &command);
    bool readCommand(std::string &command);

    WINDOW *win_main_ = nullptr;
    WINDOW *win_side_ = nullptr;
    WINDOW *win_input_ = nullptr;
    int main_h_ = 0;
    int main_w_ = 0;
    int sidebar_w_ = 0;
    int input_h_ = 3;

    console::ResizeHandler resize_handler_;
    CreatureList creatures_;
    std::vector<std::string> output = {};
};

App::App() 
    : resize_handler_([this]() { handleResize(); }) {
    creatures_.add("Goblin", 12);
    creatures_.add("Dragon", 18);
    creatures_.add("Bandit", 12);
    creatures_.add("Acolyte", 12);
    creatures_.add("Hakon", 10);
}

App::~App() = default;

void App::destroyWindows() {
    destroyWindow(&win_main_);
    destroyWindow(&win_side_);
    destroyWindow(&win_input_);
}

void App::createWindows() {
    win_main_ = newwin(main_h_, main_w_, 0, 0);
    win_side_ = newwin(main_h_, sidebar_w_, 0, main_w_);
    win_input_ = newwin(input_h_, main_w_ + sidebar_w_, main_h_, 0);
}

void App::initializeLayout() {
    int maxy, maxx;
    getmaxyx(stdscr, maxy, maxx);

    input_h_ = 3;
    main_h_ = maxy - input_h_;
    sidebar_w_ = (maxx / 4 > 20) ? maxx / 4 : 20;
    main_w_ = maxx - sidebar_w_;
}

void App::drawOutput() {
    int start = static_cast<int>(ascii_art.size()) + 2, row = 0;
    for (const auto &line : output) {
        if (start + row == main_h_ - 4 && row < output.size() - 1) {
            mvwprintw(win_main_, start + row++, 2, "%.*s", main_w_ + sidebar_w_ - 4, "...");
        }
        else if (start + row < main_h_ - 3) {
            mvwprintw(win_main_, start + row++, 2, "%.*s", main_w_ + sidebar_w_ - 4, line.c_str());
            wrefresh(win_main_);
        }
    }
}

void App::redrawMain() {
    printTo(win_main_, main_w_ - 4, ascii_art);
    if (main_h_ - 1 > ascii_art.size() + 1) {
        mvwprintw(win_main_, main_h_ - 2, 2, "%.*s", main_w_ - 4, "enter 'q' to quit, 'h' for help");
    }
    drawOutput();
    wrefresh(win_main_);
}

void App::redrawSidebar() {
    auto sidebar = creatures_.render();
    werase(win_side_);
    printTo(win_side_, sidebar_w_ - 4, sidebar);
    wrefresh(win_side_);
}

void App::redrawInput() {
    Prompt::drawInputPrompt(win_input_);
}

void App::redrawInputCommand(const std::string &command) {
    const int prompt_col = 8;
    for (size_t i = 0; i < command.size(); ++i) {
        mvwaddch(win_input_, 1, prompt_col + i, command[i]);
    }
    wmove(win_input_, 1, prompt_col + command.size());
    wrefresh(win_input_);
}

void App::redrawAll() {
    redrawMain();
    redrawSidebar();
    redrawInput();
}

void App::handleResize() {
    destroyWindows();
    endwin();
    resize_term(0, 0);
    clearok(stdscr, TRUE);
    werase(stdscr);
    refresh();

    initializeLayout();
    createWindows();
    redrawAll();
}

bool App::readCommand(std::string &command) {
    command.clear();

    const int prompt_col = 8;
    wtimeout(win_input_, 0);
    wmove(win_input_, 1, prompt_col);
    wrefresh(win_input_);

    struct pollfd fds[2];
    fds[0].fd = STDIN_FILENO;
    fds[0].events = POLLIN;
    int fd_count = 1;
    if (resize_handler_.readFd() >= 0) {
        fds[1].fd = resize_handler_.readFd();
        fds[1].events = POLLIN;
        fd_count = 2;
    }

    while (true) {
        int ready = poll(fds, fd_count, -1);

        if (ready < 0) {
            if (errno == EINTR) {
                continue;
            }
            return false;
        }

        if (fd_count > 1 && (fds[1].revents & POLLIN)) {
            resize_handler_.consumePendingResize();
            redrawInputCommand(command);
        }

        if (fds[0].revents & POLLIN) {
            while (true) {
                int ch = wgetch(win_input_);
                if (ch == ERR) {
                    break;
                }

                if (ch == '\n' || ch == '\r' || ch == KEY_ENTER) {
                    return true;
                }

                if (ch == KEY_BACKSPACE || ch == 127 || ch == '\b') {
                    if (!command.empty()) {
                        command.pop_back();
                        mvwaddch(win_input_, 1, prompt_col + static_cast<int>(command.size()), ' ');
                        wmove(win_input_, 1, prompt_col + static_cast<int>(command.size()));
                        wrefresh(win_input_);
                    }
                    continue;
                }

                if (std::isprint(ch) && command.size() < 511) {
                    command.push_back(static_cast<char>(ch));
                    mvwaddch(win_input_, 1, prompt_col + static_cast<int>(command.size()) - 1, ch);
                    wmove(win_input_, 1, prompt_col + static_cast<int>(command.size()));
                    wrefresh(win_input_);
                }
            }
        }
    }
}

int App::run() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(1);

    initializeLayout();
    createWindows();
    redrawAll();

    std::string input;
    while (readCommand(input)) {
        output.clear();
        if (!Prompt::handleInputCommand(input, creatures_, output)) {
            break;
        }

        drawOutput();
        redrawSidebar();
    }

    destroyWindows();
    endwin();
    return 0;
}

int main() {
    App app;
    return app.run();
}
