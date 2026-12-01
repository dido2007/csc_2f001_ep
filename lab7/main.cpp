#include <iostream>
#include <map>
#include <string>
#include "treemap.h"

struct account_t {
    double balance;
    std::string note;

    account_t() : balance(0), note("") {}
    account_t(double balance) : balance(balance), note("") {}
};

std::ostream& operator<<(std::ostream& os, const account_t& account) {
    os << account.balance << "€";
    if (!account.note.empty()) {
        os << " (" << account.note << ")";
    }
    return os;
}

struct lanister_t {
    std::string name;

    lanister_t() : name("") {}
    lanister_t(std::string name) : name(name) {}
    lanister_t(const char* name) : name(name) {}

    bool operator<(const lanister_t& lanister) const {
        return name < lanister.name;
    }

    bool operator==(const lanister_t& lanister) const {
        return name == lanister.name;
    }
};

std::ostream& operator<<(std::ostream& os, const lanister_t& lanister) {
    return os << lanister.name << " Lanister";
}

int main() {
    account_t a = 42;
    a.note = "best client ever";
    std::cout << a << std::endl;

    treemap_t<lanister_t, account_t> tree;
    tree["Tyrion"] = 2;
    tree["Jaime"] = 15;
    tree["Cersei"] = 63;
    tree["Tywin"] = 75;
    tree["Kevan"] = 48;
    tree["Lancel"] = 70;
    tree["Alton"] = 54;
    tree["Martyn"] = 32;
    tree["Willem"] = 6;

    tree.display();
    for (auto& [key, value] : tree) {
        std::cout << key << " => " << value << std::endl;
    }

    std::map<lanister_t, account_t> map;
    map["Tyrion"] = 2;
    map["Jaime"] = 15;
    map["Cersei"] = 63;
    map["Tywin"] = 75;
    map["Kevan"] = 48;
    map["Lancel"] = 70;
    map["Alton"] = 54;
    map["Martyn"] = 32;
    map["Willem"] = 6;

    for (auto& [key, value] : map) {
        std::cout << key << " => " << value << std::endl;
    }

    return 0;
}
