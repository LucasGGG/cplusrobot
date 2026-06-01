#pragma once

#include <string>

namespace hw8 {

struct Coord {
    double x = 0.0;
    double y = 0.0;
};

struct AmmoParams {
    std::string name;
    double mass = 0.0;
    double drag = 0.0;
    double lift = 0.0;
};

struct MissionConfig {
    Coord drone_pos;
    double altitude     = 0.0;
    double attack_speed = 0.0;
    double hit_radius   = 0.0;
    std::string ammo_name;
};

struct Target {
    int id = 0;
    Coord position;
    Coord velocity;
};

struct DropPoint {
    double fire_x = 0.0;
    double fire_y = 0.0;
    double horizontal_distance = 0.0;
    double fall_time = 0.0;
};

}
