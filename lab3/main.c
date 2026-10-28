#include <stdio.h>

#include "army.h"
#include "macro.h"
#include "monster.h"

#define MONSTER_COUNT 10

int main(void) {
    struct monster *monsters[MONSTER_COUNT] = {NULL};
    struct army *army = create_army();
    int result = 0;

    if (army == NULL) {
        fprintf(stderr, "Unable to create the army.\n");
        return 1;
    }

    for (int i = 0; i < MONSTER_COUNT; i++) {
        char name[NAME_SIZE];
        snprintf(name, sizeof(name), "Pikachu-%d", i);
        monsters[i] = create_monster(name, 100);
        if (monsters[i] == NULL || add_monster_to_army(army, monsters[i]) != 0) {
            fprintf(stderr, "Unable to add monster %d.\n", i);
            result = 1;
            break;
        }
    }

    if (result == 0) {
        display_army(army);
    }

    delete_army(army);
    for (int i = 0; i < MONSTER_COUNT; i++) {
        delete_monster(monsters[i]);
    }
    return result;
}
