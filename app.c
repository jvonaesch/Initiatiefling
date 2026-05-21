#include <ncurses.h>
#include <string.h>

#include "creature_list.h"

#define BUFFER_SIZE 512

void print_to (WINDOW *win, int width, const char *content[]);
void draw_sidebar(WINDOW *win, int width, const creature_list *creatures);
void draw_input_prompt(WINDOW *win);
int handle_input_command(const char *input, creature_list *creatures);

void draw_sidebar(WINDOW *win, int width, const creature_list *creatures) {
  const char **sidebar = creature_list_render(creatures);
  werase(win);
  if (sidebar != NULL) {
    print_to(win, width, sidebar);
    creature_lines_free(sidebar);
  }
}

void draw_input_prompt(WINDOW *win) {
  werase(win);
  box(win, 0, 0);
  mvwprintw(win, 1, 2, ">>>");
  wrefresh(win);
}

int handle_input_command(const char *input, creature_list *creatures) {
  char command[32];
  int steps = 0;
  char trailing[32];
  int parsed = sscanf(input, "%31s %d %31s", command, &steps, trailing);

  if (parsed < 1) {
    return 1;
  }

  if (strcmp(command, "q") == 0 || strcmp(command, "quit") == 0 || strcmp(command, "exit") == 0) {
    return 0;
  }

  if (strcmp(command, "n") == 0 || strcmp(command, "next") == 0) {
    if (parsed == 1) {
      steps = 1;
    } else if (parsed > 2) {
      return 1;
    }

    creature_list_move_selection(creatures, steps);
    return 1;
  }

  if (strcmp(command, "l") == 0 || strcmp(command, "last") == 0) {
    if (parsed == 1) {
      steps = 1;
    } else if (parsed > 2) {
      return 1;
    }

    creature_list_move_selection(creatures, -steps);
  }

  return 1;
}

const char *ascii_art[] = {
  "  ___      _ _   _      _   _      __ _ _           ",
  " |_ _|_ _ (_) |_(_)__ _| |_(_)___ / _| (_)_ _  __ _ ",
  "  | || ' \\| |  _| / _` |  _| / -_)  _| | | ' \\/ _` |",
  " |___|_||_|_|\\__|_\\__,_|\\__|_\\___|_| |_|_|_||_\\__, |",
  "                                              |___/ ",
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

    // Sample data
    creature_list creatures;
    creature_list_init(&creatures);
    creature_list_add(&creatures, "Goblin", 12);
    creature_list_add(&creatures, "Dragon", 18);
    creature_list_add(&creatures, "Bandit", 12);
    creature_list_add(&creatures, "Acolyte", 12);

    print_to(win_main, main_w-4, ascii_art);
    draw_sidebar(win_side, sidebar_w-4, &creatures);

    char input_buf[BUFFER_SIZE];
    while (1) {
      draw_input_prompt(win_input);

        echo();
        wgetnstr(win_input, input_buf, sizeof(input_buf)-1);
        noecho();

      if (!handle_input_command(input_buf, &creatures)) {
        break;
      }

      draw_sidebar(win_side, sidebar_w-4, &creatures);
    }

    creature_list_free(&creatures);
    delwin(win_main);
    delwin(win_side);
    delwin(win_input);
    endwin();
    return 0;
}

void print_to (WINDOW *win, int width, const char *content[]) {
    box(win, 0, 0);
    int row = 1;
    for (int i = 0; content[i]; ++i) {
        mvwprintw(win, row++, 2, "%.*s", width, content[i]);
    }
    wrefresh(win);
}
