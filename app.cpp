#include <ncurses.h>
#include <string>
#include <vector>
#include <signal.h>
#include <cstring>

#include "creature_list.hpp"
#include "prompt.hpp"

static WINDOW *win_main = nullptr;
static WINDOW *win_side = nullptr;
static WINDOW *win_input = nullptr;
static int main_h, main_w, sidebar_w, input_h;
static volatile sig_atomic_t resized = 0;

static const std::vector<std::string> ascii_art = {
        R"(  ___      _ _   _      _   _      __ _ _           )",
        R"( |_ _|_ _ (_) |_(_)__ _| |_(_)___ / _| (_)_ _  __ _ )",
        R"(  | || ' \\| |  _| / _` |  _| / -_)  _| | | ' \/ _` |)",
        R"( |___|_||_|_|\__|_\__,_|\__|_\___|_| |_|_|_||_\__, |)",
        R"(                                              |___/ )"
};

void print_to (WINDOW *win, int width, const std::vector<std::string> &content) {
    box(win, 0, 0);
    int row = 1;
    for (size_t i = 0; i < content.size(); ++i) {
        mvwprintw(win, row++, 2, "%.*s", width, content[i].c_str());
    }
    wrefresh(win);
}

extern "C" void handle_sigwinch(int signo) {
    (void)signo;
    resized = 1;
    signal(SIGWINCH, handle_sigwinch);
}

static void destroy_windows(void) {
    if (win_main != nullptr) {
        delwin(win_main);
        win_main = nullptr;
    }

    if (win_side != nullptr) {
        delwin(win_side);
        win_side = nullptr;
    }

    if (win_input != nullptr) {
        delwin(win_input);
        win_input = nullptr;
    }
}

static void create_windows(void) {
    win_main = newwin(main_h, main_w, 0, 0);
    win_side = newwin(main_h, sidebar_w, 0, main_w);
    win_input = newwin(input_h, main_w + sidebar_w, main_h, 0);
}

static void draw_sidebar(WINDOW *win, int width, const CreatureList &creatures) {
    auto sidebar = creatures.render();
    werase(win);
    print_to(win, width, sidebar);
}

static void do_resize_and_redraw(CreatureList &creatures) {
    int maxy, maxx;
    destroy_windows();
    endwin();
    resize_term(0, 0);
    clearok(stdscr, TRUE);
    werase(stdscr);
    refresh();
    getmaxyx(stdscr, maxy, maxx);

    input_h = 3;
    main_h = maxy - input_h;
    sidebar_w = (maxx / 4 > 20) ? maxx / 4 : 20;
    main_w = maxx - sidebar_w;

    create_windows();

    // Redraw content
    std::vector<std::string> art;
    for (const auto &s : ascii_art) art.emplace_back(s);
    print_to(win_main, main_w-4, art);
    draw_sidebar(win_side, sidebar_w-4, creatures);
    Prompt::drawInputPrompt(win_input);
}

class App {
public:
    int run();
};

int App::run() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(1);

    signal(SIGWINCH, handle_sigwinch);

    int maxy, maxx;
    getmaxyx(stdscr, maxy, maxx);

    input_h = 3;
    main_h = maxy - input_h;
    sidebar_w = (maxx / 4 > 20) ? maxx / 4 : 20;
    main_w = maxx - sidebar_w;

    create_windows();

    CreatureList creatures;
    creatures.add("Goblin", 12);
    creatures.add("Dragon", 18);
    creatures.add("Bandit", 12);
    creatures.add("Acolyte", 12);
    creatures.add("Hakon", 10);

    std::vector<std::string> art;
    for (const auto &s : ascii_art) art.emplace_back(s);
    print_to(win_main, main_w-4, art);
    draw_sidebar(win_side, sidebar_w-4, creatures);

    const int BUFFER_SIZE = 512;
    char input_buf[BUFFER_SIZE];
    while (1) {
        Prompt::drawInputPrompt(win_input);

        echo();
        wgetnstr(win_input, input_buf, sizeof(input_buf)-1);
        noecho();

        if (!Prompt::handleInputCommand(std::string(input_buf), creatures)) break;

        draw_sidebar(win_side, sidebar_w-4, creatures);

        if (resized) {
            resized = 0;
            do_resize_and_redraw(creatures);
        }
    }

    destroy_windows();
    endwin();
    return 0;
}

int main() {
    App app;
    return app.run();
}
