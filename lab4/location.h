#pragma once

#include <cstddef>
#include <string>

struct location_t {
    std::string name;
    double latitude;
    double longitude;
    location_t** neighbors = nullptr;
    std::size_t nb_neighbors = 0;

    // constructeur
    location_t(std::string name,double latitude, double longitude);
    ~location_t();

    location_t(const location_t&) = delete;
    location_t& operator=(const location_t&) = delete;

    void set_neighbors(location_t* list[]);

    double distance_to(location_t* to);

};
