#include <string>
#include "node_t.hpp"
#include <iostream>

int main(){
    node_t* add = new add_t;
    node_t* set = new set_t;
    symbol_t* a = new symbol_t { "a" };
    frame_t* frame = new frame_t;

    list_t* assignment = new list_t;
    assignment->append(set);
    assignment->append(a);
    assignment->append(new integer_t { 37 });
    std::cout << assignment->to_string() << " => " << assignment->eval(frame)->to_string() << std::endl;

    list_t* ast = new list_t;
    ast->append(add);
    ast->append(new list_t);
    ast->at(1)->as_list()->append(add);
    ast->at(1)->as_list()->append(a);
    ast->at(1)->as_list()->append(new integer_t { 2 });
    ast->append(new integer_t { 3 });

    std::cout << ast->to_string() << " => " << ast->eval(frame)->to_string() << std::endl;

    return 0;
}
