#include <ncurses.h>
#include <string.h>
#include <signal.h>

#include "creature_list.h"
#include "prompt.h"

#define BUFFER_SIZE 512

static WINDOW *win_main = NULL;
static WINDOW *win_side = NULL;
static WINDOW *win_input = NULL;
static int main_h, main_w, sidebar_w, input_h;
static volatile sig_atomic_t resized = 0;

const char *ascii_art[] = {
  "  ___      _ _   _      _   _      __ _ _           ",
  " |_ _|_ _ (_) |_(_)__ _| |_(_)___ / _| (_)_ _  __ _ ",
  "  | || ' \\| |  _| / _` |  _| / -_)  _| | | ' \\/ _` |",
  " |___|_||_|_|\\__|_\\__,_|\\__|_\\___|_| |_|_|_||_\\__, |",
  "                                              |___/ ",
  NULL
};

void print_to (WINDOW *win, int width, const char *content[]) {
    box(win, 0, 0);
    int row = 1;
    for (int i = 0; content[i]; ++i) {
        mvwprintw(win, row++, 2, "%.*s", width, content[i]);
    }
    wrefresh(win);
}

static void handle_sigwinch(int signo) {
    (void)signo;
    resized = 1;
    signal(SIGWINCH, handle_sigwinch);
}

static void destroy_windows(void) {
    if (win_main != NULL) {
        delwin(win_main);
        win_main = NULL;
    }

    if (win_side != NULL) {
        delwin(win_side);
        win_side = NULL;
    }

    if (win_input != NULL) {
        delwin(win_input);
        win_input = NULL;
    }
}

static void create_windows(void) {
    win_main = newwin(main_h, main_w, 0, 0);
    win_side = newwin(main_h, sidebar_w, 0, main_w);
    win_input = newwin(input_h, main_w + sidebar_w, main_h, 0);
}

static void draw_sidebar(WINDOW *win, int width, const creature_list *creatures) {
    const char **sidebar = creature_list_render(creatures);
    werase(win);
    if (sidebar != NULL) {
        print_to(win, width, sidebar);
        creature_lines_free(sidebar);
    }
}

static void do_resize_and_redraw(creature_list *creatures) {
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
    print_to(win_main, main_w-4, ascii_art);
    draw_sidebar(win_side, sidebar_w-4, creatures);
    draw_input_prompt(win_input);
}

int main() {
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

    // Sample data
    creature_list creatures;
    creature_list_init(&creatures);
    creature_list_add(&creatures, "Goblin", 12);
    creature_list_add(&creatures, "Dragon", 18);
    creature_list_add(&creatures, "Bandit", 12);
    creature_list_add(&creatures, "Acolyte", 12);
    creature_list_add(&creatures, "Hakon", 10);

    print_to(win_main, main_w-4, ascii_art);
    draw_sidebar(win_side, sidebar_w-4, &creatures);

    char input_buf[BUFFER_SIZE];
    while (1) {
        draw_input_prompt(win_input);

        echo();
        wgetnstr(win_input, input_buf, sizeof(input_buf)-1);
        noecho();

        if (!handle_input_command(input_buf, &creatures)) break;

        draw_sidebar(win_side, sidebar_w-4, &creatures);

        if (resized) {
            resized = 0;
            do_resize_and_redraw(&creatures);
        }
    }

    creature_list_free(&creatures);
    destroy_windows();
    endwin();
    return 0;
}
