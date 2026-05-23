#include "ballistics.hpp"

#include <array>
#include <cmath>
#include <string>

namespace ballistics {

namespace {

constexpr double kG = 9.81;
constexpr double kEps = 1e-9;

// Жорстко задана таблиця боєприпасів. Значення — з матеріалів ДЗ 1.
// std::array обрано замість std::vector, бо набір сталий на час життя процесу
// і відомий під час компіляції.
const std::array<AmmoParams, 5> kAmmoTable{{
  {"VOG-17", 0.35, 0.07, 0.0},
  {"M67", 0.60, 0.10, 0.0},
  {"RKG-3", 1.20, 0.10, 0.0},
  {"GLIDING-VOG", 0.45, 0.10, 1.0},
  {"GLIDING-RKG", 1.40, 0.10, 1.0},
}};

// Час падіння бомби: розв'язок кубічного рівняння a·t³ + b·t + c = 0
// методом Кардано (тригонометрична форма). Коефіцієнти a, b, c виведені
// в матеріалах ДЗ 1 з рівнянь руху з лінійним опором.
auto solve_time_of_flight(double z0, double v0, double drag, double mass, double lift) -> double
{
  const double a = drag * kG * mass - 2.0 * drag * drag * lift * v0;
  const double b = -3.0 * kG * mass * mass + 3.0 * drag * lift * mass * v0;
  const double c = 6.0 * mass * mass * z0;

  const double p = -(b * b) / (3.0 * a * a);
  const double q = 2.0 * (b * b * b) / (27.0 * a * a * a) + c / a;

  const double arg = (3.0 * q) / (2.0 * p) * std::sqrt(-3.0 / p);
  if (arg < -1.0 || arg > 1.0) {
    throw BallisticsError("ballistic equation has no real root for the given inputs");
  }

  const double phi = std::acos(arg);
  const double t = 2.0 * std::sqrt(-p / 3.0) * std::cos((phi + 4.0 * M_PI) / 3.0) - b / (3.0 * a);
  if (!(t > 0.0)) {
    throw BallisticsError("ballistic equation produced non-positive fall time");
  }
  return t;
}

// Горизонтальна дистанція польоту бомби (ряд за степенями t до t⁵).
// Залежить від часу падіння, параметрів бомби і швидкості пуску.
auto compute_horizontal_distance(double t, double v0, double drag, double mass, double lift) -> double
{
  const double m2 = mass * mass;
  const double m3 = m2 * mass;
  const double m4 = m3 * mass;
  const double d2 = drag * drag;
  const double d3 = d2 * drag;
  const double d4 = d3 * drag;
  const double l2 = lift * lift;
  const double l3 = l2 * lift;
  const double l4 = l3 * lift;
  const double one_plus_l2 = 1.0 + l2;
  const double t2 = t * t;
  const double t3 = t2 * t;
  const double t4 = t3 * t;
  const double t5 = t4 * t;

  double h = v0 * t;
  h += -t2 * drag * v0 / (2.0 * mass);
  h += t3 * (6.0 * drag * kG * lift * mass - 6.0 * d2 * (l2 - 1.0) * v0) / (36.0 * m2);
  h += t4 * (-6.0 * d2 * kG * lift * (1.0 + l2 + l4) * mass + 3.0 * d3 * l2 * one_plus_l2 * v0 + 6.0 * d3 * l4 * one_plus_l2 * v0) /
       (36.0 * one_plus_l2 * one_plus_l2 * m3);
  h += t5 * (3.0 * d3 * kG * l3 * mass - 3.0 * d4 * l2 * one_plus_l2 * v0) / (36.0 * one_plus_l2 * m4);
  return h;
}

}  // namespace

auto find_ammo(const std::string& name) -> const AmmoParams&
{
  for (const auto& ammo : kAmmoTable) {
    if (ammo.name == name) {
      return ammo;
    }
  }
  throw UnknownAmmoError(name);
}

auto compute_drop_solution(const BallisticsInput& input) -> DropSolution
{
  if (!(input.drone_z > 0.0)) {
    throw BallisticsError("drone altitude must be > 0");
  }
  if (!(input.attack_speed > 0.0)) {
    throw BallisticsError("attack speed must be > 0");
  }
  if (!(input.acceleration_path > 0.0)) {
    throw BallisticsError("acceleration path must be > 0");
  }

  const AmmoParams& ammo = find_ammo(input.ammo_name);

  const double fall_time = solve_time_of_flight(input.drone_z, input.attack_speed, ammo.drag, ammo.mass, ammo.lift);
  const double h_dist = compute_horizontal_distance(fall_time, input.attack_speed, ammo.drag, ammo.mass, ammo.lift);

  // Точка скиду — на відстані H від цілі у напрямку дрона ("Стало (ДЗ 3)" з ТЗ).
  const double dx = input.target_x - input.drone_x;
  const double dy = input.target_y - input.drone_y;
  const double dist = std::sqrt(dx * dx + dy * dy);

  DropSolution solution{};
  solution.horizontal_distance = h_dist;
  solution.fall_time = fall_time;

  if (dist < kEps) {
    // Дрон уже над ціллю: точка скиду збігається з нею.
    solution.fire_x = input.target_x;
    solution.fire_y = input.target_y;
  }
  else {
    solution.fire_x = input.target_x - dx / dist * h_dist;
    solution.fire_y = input.target_y - dy / dist * h_dist;
  }
  return solution;
}

}  // namespace ballistics
