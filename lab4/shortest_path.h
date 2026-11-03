#pragma once

#include "location.h"

struct node_t {
    node_t* next;
    location_t* location;
    node_t* from;
    double from_origin;
    double total;
    bool visited;

    node_t(location_t* location, node_t* from, double from_origin,
           double total, node_t* next);
};

struct shortest_path_t {
    node_t* head;
    node_t* base;
    location_t* from;
    location_t* to;

    shortest_path_t(location_t* from, location_t* to);
    ~shortest_path_t();

    shortest_path_t(const shortest_path_t&) = delete;
    shortest_path_t& operator=(const shortest_path_t&) = delete;

    void compute();
    void display();
};
