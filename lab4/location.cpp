#include "location.h"
#include <algorithm>
#include <cmath>
#include <numbers>

// CONSTRUCTEUR
location_t::location_t(std::string name_arg,double latitude_arg, double longitude_arg)
    : name(name_arg)
    , latitude(latitude_arg)
    , longitude(longitude_arg) {}

void location_t::set_neighbors(location_t* list[]) {
    neighbors = list;

    nb_neighbors = 0;
    while (list[nb_neighbors] != nullptr) {
        ++nb_neighbors;
    }
}

location_t::~location_t(){
    delete[] neighbors;
}

double location_t::distance_to(location_t* to) {
    constexpr double earth_radius = 6378.0;
    const double cosine = std::sin(to->latitude) * std::sin(latitude)
        + std::cos(to->longitude - longitude) * std::cos(to->latitude) * std::cos(latitude);
    // Floating point rounding can put the cosine slightly outside [-1, 1].
    return earth_radius * (std::numbers::pi / 2 - std::asin(std::clamp(cosine, -1.0, 1.0)));
}
