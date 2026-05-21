#include "prompt.h"

#include <string.h>
#include <stdio.h>

void draw_input_prompt(WINDOW *win) {
    werase(win);
    box(win, 0, 0);
    mvwprintw(win, 1, 2, "-|==> ");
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
