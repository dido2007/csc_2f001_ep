#include <stdio.h>
#include <stdlib.h>

#include "army.h"

struct node {
    struct monster *monster;
    struct node *next;
};

struct army {
    struct node *first;
    struct node *last;
    int stars;
};

struct army *create_army(void) {
    struct army *army = malloc(sizeof(*army));
    if (army == NULL) {
        return NULL;
    }
    army->first = NULL;
    army->last = NULL;
    army->stars = 0;
    return army;
}

int add_monster_to_army(struct army *army, struct monster *monster) {
    if (army == NULL || monster == NULL) {
        return -1;
    }
    struct node *node = malloc(sizeof(*node));
    if (node == NULL) {
        return -1;
    }
    node->monster = monster;
    node->next = NULL;
    if (army->last == NULL) {
        army->first = node;
    } else {
        army->last->next = node;
    }
    army->last = node;
    return 0;
}

void display_army(const struct army *army) {
    if (army == NULL) {
        return;
    }
    printf("This is a %d stars army\n", army->stars);
    for (const struct node *node = army->first; node != NULL; node = node->next) {
        display_monster(node->monster);
    }
}

void delete_army(struct army *army) {
    if (army == NULL) {
        return;
    }
    struct node *node = army->first;
    while (node != NULL) {
        struct node *next = node->next;
        free(node);
        node = next;
    }
    free(army);
}
