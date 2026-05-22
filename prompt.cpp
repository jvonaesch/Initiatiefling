#include "prompt.hpp"

#include <cstring>
#include <cstdio>

void Prompt::drawInputPrompt(WINDOW *win) {
    werase(win);
    box(win, 0, 0);
    mvwprintw(win, 1, 2, "-|==> ");
    wrefresh(win);
}

bool Prompt::handleInputCommand(const std::string &input, CreatureList &creatures) {
    char command[32];
    int steps = 0;
    char trailing[32];
    int parsed = std::sscanf(input.c_str(), "%31s %d %31s", command, &steps, trailing);

    if (parsed < 1) return true;

    if (std::strncmp(command, "q", 32) == 0 || std::strncmp(command, "quit", 32) == 0 || std::strncmp(command, "exit", 32) == 0) {
        return false;
    }

    if (std::strcmp(command, "n") == 0 || std::strcmp(command, "next") == 0) {
        if (parsed == 1) steps = 1;
        else if (parsed > 2) return true;
        creatures.moveSelection(steps);
        return true;
    }

    if (std::strcmp(command, "l") == 0 || std::strcmp(command, "last") == 0) {
        if (parsed == 1) steps = 1;
        else if (parsed > 2) return true;
        creatures.moveSelection(-steps);
    }

    return true;
}
