#ifndef CREATURE_LIST_H
#define CREATURE_LIST_H

#include <stddef.h>

#define CREATURE_NAME_SIZE 128

typedef struct creature {
    char name[CREATURE_NAME_SIZE];
    int initiative;
} creature;

typedef struct creature_list {
    creature *items;
    size_t count;
    size_t capacity;
    size_t selected_index;
} creature_list;

void creature_list_init(creature_list *list);
void creature_list_free(creature_list *list);
int creature_list_add(creature_list *list, const char *name, int initiative);
void creature_list_move_selection(creature_list *list, int delta);
const char **creature_list_render(const creature_list *list);
void creature_lines_free(const char **lines);

#endif