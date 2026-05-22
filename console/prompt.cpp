#include "prompt.hpp"

#include <cstring>
#include <cstdio>

#define BUFFER_SIZE 512

static const std::vector<std::string> help_text = {
    "help:",
    " 'h' or 'help' to show this help message.",
    " 'l' or 'last' to move to the previous creature.",
    " 'n' or 'next' to move to the next creature.",
    //" - You can optionally provide a number after 'n' or 'l' to move multiple steps (e.g., 'n 2').",
    " 'q', 'quit', or 'exit' to exit the application."
};

void Prompt::drawInputPrompt(WINDOW *win) {
    werase(win);
    box(win, 0, 0);
    mvwprintw(win, 1, 2, "-|==> ");
    wrefresh(win);
}

bool Prompt::handleInputCommand(const std::string &input, CreatureList &creatures, std::vector<std::string> &output) {
    char command[BUFFER_SIZE];
    int steps = 0;
    char trailing[BUFFER_SIZE];
    int parsed = std::sscanf(input.c_str(), "%31s %d %31s", command, &steps, trailing);

    if (parsed < 1) return true;

    if (
        std::strncmp(command, "q", BUFFER_SIZE) == 0 || 
        std::strncmp(command, "quit", BUFFER_SIZE) == 0 || 
        std::strncmp(command, "exit", BUFFER_SIZE) == 0) {
        return false;
    }

    if (
        std::strcmp(command, "n") == 0 || 
        std::strcmp(command, "next") == 0) {
        if (parsed == 1) steps = 1;
        else if (parsed > 2) return true;
        creatures.moveSelection(steps);
        return true;
    }

    if (
        std::strcmp(command, "l") == 0 || 
        std::strcmp(command, "last") == 0) {
        if (parsed == 1) steps = 1;
        else if (parsed > 2) return true;
        creatures.moveSelection(-steps);
    }

    if (
        std::strcmp(command, "h") == 0 || 
        std::strcmp(command, "help") == 0) {
        for (const auto &line : help_text) {
            output.push_back(line);
        }
        return true;
    }

    return true;
}
