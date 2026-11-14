#include "node_t.hpp"
#include <string>
#include <iostream>
#include <cstdlib>

void error(std::string str) __attribute__((noreturn));

void error(std::string str) {
    std::cout << "Error: " << str << std::endl;
    exit(1);
}

node_t* node_t::eval(frame_t* frame) {
    return this;
}

node_t* node_t::apply(list_t* list, frame_t* frame) {
    error("Cannot apply to this node");
}

std::string node_t::to_string() {
    return "???";
}

list_t* node_t::as_list() {
    error("A node is not necessarily a list");
}

uintptr_t node_t::int_value() {
    error("This node is not an integer");
}

bool node_t::is(std::string id) {
    return false;
}

// INTEGER_T

integer_t::integer_t(uintptr_t value)
    : value(value) {}

std::string integer_t::to_string() {
    return std::to_string(value);
}

uintptr_t integer_t::int_value() {
    return value;
}

// LIST_T

list_t::list_t()
    : elements(nullptr), nb_elements(0), capacity(0) {}

list_t* list_t::as_list() {
    return this;
}

size_t list_t::size() {
    return nb_elements;
}

node_t* list_t::at(size_t i) {
    if (i >= nb_elements) {
        error("The index i is higher than the number of elements");
    }
    return elements[i];
}

void list_t::set_at(size_t i, node_t* value) {
    if (i >= nb_elements) {
        error("The index i to set is higher than the number of elements");
    }
    elements[i] = value;
}

void list_t::append(node_t* value) {
    if (nb_elements == capacity) {
        size_t new_capacity = 0;
        if (capacity == 0) {
            new_capacity = 1;
        }
        else {
            new_capacity = capacity*2;
        }

        node_t** new_elements = new node_t*[new_capacity];

        for (size_t i = 0; i < nb_elements; i++) {
            new_elements[i] = elements[i];
        }

        delete[] elements;
        elements = new_elements;
        capacity = new_capacity;
    }

    elements[nb_elements] = value;
    nb_elements++;
}

std::string list_t::to_string() {
    std::string result = "(";

    for (size_t i = 0; i < nb_elements; i++) {
        if (i > 0) {
            result += " ";
        }
        result += elements[i]->to_string();
    }

    result += ")";
    return result;
}

node_t* list_t::eval(frame_t* frame) {
    return at(0)->eval(frame)->apply(this, frame);
}

// KEYWORDS

keyword_t::keyword_t(std::string id)
    : id(id) {}

std::string keyword_t::to_string() {
    return "<" + id + ">";
}

add_t::add_t()
    : keyword_t("+") {}

node_t* add_t::apply(list_t* list, frame_t* frame) {
    uintptr_t result = 0;

    for (size_t i = 1; i < list->size(); i++) {
        result += list->at(i)->eval(frame)->int_value();
    }

    return new integer_t { result };
}

// SYMBOL_T AND FRAME_T

symbol_t::symbol_t(std::string id)
    : id(id) {}

bool symbol_t::is(std::string id) {
    return this->id == id;
}

std::string symbol_t::to_string() {
    return id;
}

node_t* symbol_t::eval(frame_t* frame) {
    return frame->get(this);
}

void frame_t::set(node_t* sym, node_t* value) {
    for (size_t i = 0; i < size(); i++) {
        list_t* entry = at(i)->as_list();
        if (sym->is(entry->at(0)->to_string())) {
            entry->set_at(1, value);
            return;
        }
    }

    list_t* entry = new list_t;
    entry->append(sym);
    entry->append(value);
    append(entry);
}

node_t* frame_t::get(node_t* sym) {
    for (size_t i = 0; i < size(); i++) {
        list_t* entry = at(i)->as_list();
        if (sym->is(entry->at(0)->to_string())) {
            return entry->at(1);
        }
    }

    error("Unknown symbol: " + sym->to_string());
}

set_t::set_t()
    : keyword_t("set!") {}

node_t* set_t::apply(list_t* list, frame_t* frame) {
    if (list->size() != 3) {
        error("set! expects a symbol and a value");
    }
    node_t* sym = list->at(1);
    if (!sym->is(sym->to_string())) {
        error("set! expects a symbol");
    }

    node_t* value = list->at(2)->eval(frame);
    frame->set(sym, value);
    return value;
}
