#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

#include "army.h"

struct army {
    struct monster **monsters;
    int top;
    int capacity;
};

struct army *create_army(void) {
    struct army *army = malloc(sizeof(*army));
    if (army == NULL) {
        return NULL;
    }
    army->monsters = NULL;
    army->top = -1;
    army->capacity = 0;
    return army;
}

int add_monster_to_army(struct army *army, struct monster *monster) {
    if (army == NULL || monster == NULL) {
        return -1;
    }
    if (army->top + 1 == army->capacity) {
        if (army->capacity > INT_MAX / 2) {
            return -1;
        }
        int new_capacity = army->capacity == 0 ? 1 : army->capacity * 2;
        if ((size_t)new_capacity > SIZE_MAX / sizeof(*army->monsters)) {
            return -1;
        }
        struct monster **new_monsters =
            realloc(army->monsters, (size_t)new_capacity * sizeof(*new_monsters));
        if (new_monsters == NULL) {
            return -1;
        }
        army->monsters = new_monsters;
        army->capacity = new_capacity;
    }
    army->monsters[++army->top] = monster;
    return 0;
}

void display_army(const struct army *army) {
    if (army == NULL) {
        return;
    }
    for (int i = 0; i <= army->top; i++) {
        display_monster(army->monsters[i]);
    }
}

void delete_army(struct army *army) {
    if (army != NULL) {
        free(army->monsters);
        free(army);
    }
}
