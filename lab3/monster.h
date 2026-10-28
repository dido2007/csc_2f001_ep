#ifndef MONSTER_H
#define MONSTER_H

#include "macro.h"

struct monster {
    char name[NAME_SIZE];
    int health_points;
};

struct monster *create_monster(const char *name, int health_points);
void display_monster(const struct monster *monster);
void delete_monster(struct monster *monster);

#endif
