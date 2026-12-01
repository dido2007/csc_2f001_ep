#include <iostream>
#include <string>
#include <vector>

struct monster_t {
    std::string name;
    int health;
};

std::ostream& operator<<(std::ostream& os, const monster_t& monster) {
    return os << monster.name << " (" << monster.health << " HP)";
}

int main() {
    monster_t pikachu { "Pikachu", 100 };
    std::cout << pikachu << std::endl;

    std::vector<monster_t> army;
    for (int i = 0; i < 10; i++) {
        army.push_back(monster_t { "Pikachu-" + std::to_string(i), 100 });
    }

    for (auto& monster : army) {
        std::cout << monster << std::endl;
    }

    return 0;
}
