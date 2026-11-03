#include "shortest_path.h"

#include <iostream>

node_t::node_t(location_t* location_arg, node_t* from_arg,
               double from_origin_arg, double total_arg, node_t* next_arg)
    : next(next_arg), location(location_arg), from(from_arg),
      from_origin(from_origin_arg), total(total_arg), visited(false) {}

shortest_path_t::shortest_path_t(location_t* from_arg, location_t* to_arg)
    : head(nullptr), base(nullptr), from(from_arg), to(to_arg) {}

shortest_path_t::~shortest_path_t() {
    while (head != nullptr) {
        node_t* next = head->next;
        delete head;
        head = next;
    }
}

void shortest_path_t::compute() {
    // Allow compute to be called again on the same search object.
    while (head != nullptr) {
        node_t* next = head->next;
        delete head;
        head = next;
    }

    head = new node_t(from, nullptr, 0.0, from->distance_to(to), nullptr);

    while (true) {
        base = nullptr;
        for (node_t* n = head; n != nullptr; n = n->next) {
            if (!n->visited && (base == nullptr || n->total < base->total)) {
                base = n;
            }
        }

        if (base == nullptr || base->location == to) {
            return;
        }

        base->visited = true;
        for (std::size_t i = 0; i < base->location->nb_neighbors; ++i) {
            location_t* cur = base->location->neighbors[i];
            const double from_origin = base->from_origin + base->location->distance_to(cur);
            const double total = from_origin + cur->distance_to(to);

            node_t* found = nullptr;
            for (node_t* n = head; n != nullptr; n = n->next) {
                if (n->location == cur) {
                    found = n;
                    break;
                }
            }

            if (found == nullptr) {
                head = new node_t(cur, base, from_origin, total, head);
            } else if (from_origin < found->from_origin) {
                found->from = base;
                found->from_origin = from_origin;
                found->total = total;
                found->visited = false;
            }
        }
    }
}

namespace {
void display_node(const node_t* node, const location_t* origin) {
    if (node->from != nullptr) {
        display_node(node->from, origin);
    }
    std::cout << "  * " << node->location->name << " at " << node->from_origin
              << " km from " << origin->name << '\n';
}
}

void shortest_path_t::display() {
    if (base == nullptr || base->location != to) {
        std::cout << "unable to find a path from " << from->name
                  << " to " << to->name << '\n';
        return;
    }

    std::cout << "path from " << from->name << " to " << to->name << '\n';
    display_node(base, from);
}
