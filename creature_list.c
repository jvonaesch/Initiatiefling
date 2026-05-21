#include "creature_list.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int creature_list_should_insert_before(const creature *existing, const creature *incoming) {
    if (existing->initiative != incoming->initiative) {
        return existing->initiative < incoming->initiative;
    }

    return strcmp(existing->name, incoming->name) > 0;
}

static char *creature_list_make_line(const char *name, int initiative, int selected) {
    const char *prefix = selected ? " > " : " - ";
    size_t required = strlen(prefix) + strlen(name) + 16;

    char *line = malloc(required);
    if (line == NULL) {
        return NULL;
    }

    snprintf(line, required, "%s%s (%d)", prefix, name, initiative);
    return line;
}

void creature_list_init(creature_list *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
    list->selected_index = 0;
}

void creature_list_free(creature_list *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
    list->selected_index = 0;
}

int creature_list_add(creature_list *list, const char *name, int initiative) {
    if (list->count == list->capacity) {
        size_t new_capacity = list->capacity == 0 ? 8 : list->capacity * 2;
        creature *new_items = realloc(list->items, new_capacity * sizeof(*new_items));
        if (new_items == NULL) {
            return 0;
        }

        list->items = new_items;
        list->capacity = new_capacity;
    }

    creature entry;
    strncpy(entry.name, name, CREATURE_NAME_SIZE - 1);
    entry.name[CREATURE_NAME_SIZE - 1] = '\0';
    entry.initiative = initiative;

    size_t insert_at = list->count;
    while (insert_at > 0 && creature_list_should_insert_before(&list->items[insert_at - 1], &entry)) {
        list->items[insert_at] = list->items[insert_at - 1];
        --insert_at;
    }

    list->items[insert_at] = entry;
    ++list->count;

    if (list->count == 1) {
        list->selected_index = 0;
    } else if (insert_at <= list->selected_index) {
        ++list->selected_index;
    }

    return 1;
}

void creature_list_move_selection(creature_list *list, int delta) {
    if (list->count == 0 || delta == 0) {
        return;
    }

    size_t steps = (size_t)(delta < 0 ? -delta : delta) % list->count;
    if (steps == 0) {
        return;
    }

    if (delta < 0) {
        list->selected_index = (list->selected_index + list->count - steps) % list->count;
        return;
    }

    list->selected_index = (list->selected_index + steps) % list->count;
}

const char **creature_list_render(const creature_list *list) {
    const char **lines = calloc(list->count + 2, sizeof(*lines));
    if (lines == NULL) {
        return NULL;
    }

    lines[0] = "Creatures:";

    for (size_t i = 0; i < list->count; ++i) {
        lines[i + 1] = creature_list_make_line(list->items[i].name, list->items[i].initiative, i == list->selected_index);
        if (lines[i + 1] == NULL) {
            creature_lines_free(lines);
            return NULL;
        }
    }

    lines[list->count + 1] = NULL;
    return lines;
}

void creature_lines_free(const char **lines) {
    if (lines == NULL) {
        return;
    }

    for (size_t i = 1; lines[i] != NULL; ++i) {
        free((void *)lines[i]);
    }

    free((void *)lines);
}