#pragma once

#include <stdexcept>
#include <string>

namespace ballistics {

struct BallisticsInput {
  double drone_x;
  double drone_y;
  double drone_z;
  double target_x;
  double target_y;
  double attack_speed;
  double acceleration_path;
  std::string ammo_name;
};


struct DropSolution {
  double fire_x;
  double fire_y;
  double horizontal_distance;
  double fall_time;
};

struct AmmoParams {
  std::string name;
  double mass;
  double drag;
  double lift;
};


class UnknownAmmoError : public std::runtime_error {
public:
  explicit UnknownAmmoError(const std::string& name) : std::runtime_error("unknown ammo: " + name)
  {
  }
};


class BallisticsError : public std::runtime_error {
public: using std::runtime_error::runtime_error;
};

auto find_ammo(const std::string& name) -> const AmmoParams&;


auto compute_drop_solution(const BallisticsInput& input) -> DropSolution;

}  // namespace ballistics
