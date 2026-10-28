#include <stdio.h>
#include <stdlib.h>

#include "monster.h"

struct monster *create_monster(const char *name, int health_points) {
    if (name == NULL) {
        return NULL;
    }

    struct monster *monster = malloc(sizeof(*monster));
    if (monster == NULL) {
        return NULL;
    }

    snprintf(monster->name, sizeof(monster->name), "%s", name);
    monster->health_points = health_points;
    return monster;
}

void display_monster(const struct monster *monster) {
    if (monster != NULL) {
        printf("Monster Name: %s, Health Points: %d\n",
               monster->name, monster->health_points);
    }
}

void delete_monster(struct monster *monster) {
    free(monster);
}
