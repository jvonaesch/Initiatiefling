#include <ncurses.h>
#include <string.h>

#define BUFFER_SIZE 512

void print_to ();

const char *ascii_art[] = {
  "  ___      _ _   _      _   _      __ _ _           ",
  " |_ _|_ _ (_) |_(_)__ _| |_(_)___ / _| (_)_ _  __ _ ",
  "  | || ' \\| |  _| / _` |  _| / -_)  _| | | ' \\/ _` |",
  " |___|_||_|_|\\__|_\\__,_|\\__|_\\___|_| |_|_|_||_\\__, |",
  "                                              |___/ ",
  NULL
};

const char *sidebar[] = {
  "Status:",
  " - Ready",
  "",
  "Info:",
  " - v1.0",
  "",
  "Commands:",
  " - help",
  " - quit",
  NULL
};

int main() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(1);

    int maxy, maxx;
    getmaxyx(stdscr, maxy, maxx);

    int input_h = 3;
    int main_h = maxy - input_h;
    int sidebar_w = (maxx / 4 > 20) ? maxx / 4 : 20;
    int main_w = maxx - sidebar_w;

    WINDOW *win_main = newwin(main_h, main_w, 0, 0);
    WINDOW *win_side = newwin(main_h, sidebar_w, 0, main_w);
    WINDOW *win_input = newwin(input_h, maxx, main_h, 0);

    print_to(win_main, main_w-4, ascii_art);
    print_to(win_side, sidebar_w-4, sidebar);

    char input_buf[BUFFER_SIZE];
    while (1) {
        // Take input
        werase(win_input);
        box(win_input, 0, 0);
        mvwprintw(win_input, 1, 2, ">>> ");
        wrefresh(win_input);

        echo();
        wgetnstr(win_input, input_buf, sizeof(input_buf)-1);
        noecho();
        
        if (strncmp(input_buf, "quit", BUFFER_SIZE)==0 || strncmp(input_buf, "exit", BUFFER_SIZE)==0) break;
        // show response in main window (simple)
        mvwprintw(win_main, main_h-3, 2, "You entered: %.*s", main_w-6, input_buf);
        wrefresh(win_main);
    }

    delwin(win_main);
    delwin(win_side);
    delwin(win_input);
    endwin();
    return 0;
}

void print_to (WINDOW *win, int width, char *content[]) {
    box(win, 0, 0);
    int row = 1;
    for (int i = 0; content[i]; ++i) {
        mvwprintw(win, row++, 2, "%.*s", width, content[i]);
    }
    wrefresh(win);
}
