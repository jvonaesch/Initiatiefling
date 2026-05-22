#ifndef PROMPT_HPP
#define PROMPT_HPP

#include <ncurses.h>
#include <string>

#include "creature_list.hpp"

class Prompt {
public:
    static void drawInputPrompt(WINDOW *win);
    static bool handleInputCommand(const std::string &input, CreatureList &creatures);
};

#endif
