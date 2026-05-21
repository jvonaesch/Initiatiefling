#ifndef PROMPT_H
#define PROMPT_H

#include <ncurses.h>
#include "creature_list.h"

void draw_input_prompt(WINDOW *win);
int handle_input_command(const char *input, creature_list *creatures);

#endif