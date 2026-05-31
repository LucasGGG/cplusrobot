#include "ballistic_solver.hpp"

#include <cmath>
#include <stdexcept>

namespace hw7 {

namespace {

constexpr double kG = 9.81;
constexpr double kEps = 1e-9;

// Час падіння — кубічне рівняння a·t^3 + b·t + c = 0, метод Кардано.
double solve_time_of_flight(double z0, double v0, double d, double m, double l)
{
    const double a = d * kG * m - 2.0 * d * d * l * v0;
    const double b = -3.0 * kG * m * m + 3.0 * d * l * m * v0;
    const double c = 6.0 * m * m * z0;

    const double p = -(b * b) / (3.0 * a * a);
    const double q = 2.0 * (b * b * b) / (27.0 * a * a * a) + c / a;

    const double arg = (3.0 * q) / (2.0 * p) * std::sqrt(-3.0 / p);
    if (arg < -1.0 || arg > 1.0) {
        throw std::runtime_error("AnalyticalSolver: ballistic equation has no real root");
    }

    const double phi = std::acos(arg);
    const double t = 2.0 * std::sqrt(-p / 3.0) * std::cos((phi + 4.0 * M_PI) / 3.0) - b / (3.0 * a);
    if (!(t > 0.0)) {
        throw std::runtime_error("AnalyticalSolver: non-positive fall time");
    }
    return t;
}

// Горизонтальна дистанція бомби — ряд за степенями t до t^5.
double compute_horizontal_distance(double t, double v0, double d, double m, double l)
{
    const double m2 = m * m, m3 = m2 * m, m4 = m3 * m;
    const double d2 = d * d, d3 = d2 * d, d4 = d3 * d;
    const double l2 = l * l, l3 = l2 * l, l4 = l3 * l;
    const double one_plus_l2 = 1.0 + l2;
    const double t2 = t * t, t3 = t2 * t, t4 = t3 * t, t5 = t4 * t;

    double h = v0 * t;
    h += -t2 * d * v0 / (2.0 * m);
    h += t3 * (6.0 * d * kG * l * m - 6.0 * d2 * (l2 - 1.0) * v0) / (36.0 * m2);
    h += t4 *
         (-6.0 * d2 * kG * l * (1.0 + l2 + l4) * m + 3.0 * d3 * l2 * one_plus_l2 * v0 +
          6.0 * d3 * l4 * one_plus_l2 * v0) /
         (36.0 * one_plus_l2 * one_plus_l2 * m3);
    h += t5 * (3.0 * d3 * kG * l3 * m - 3.0 * d4 * l2 * one_plus_l2 * v0) / (36.0 * one_plus_l2 * m4);
    return h;
}

}  // namespace

DropPoint AnalyticalSolver::solve(Coord drone_pos, Coord target_pos, double altitude, double attack_speed,
                                  const AmmoParams& ammo)
{
    if (!(altitude > 0.0)) {
        throw std::runtime_error("AnalyticalSolver: altitude must be > 0");
    }
    if (!(attack_speed > 0.0)) {
        throw std::runtime_error("AnalyticalSolver: attack_speed must be > 0");
    }

    const double fall_time = solve_time_of_flight(altitude, attack_speed, ammo.drag, ammo.mass, ammo.lift);
    const double h_dist    = compute_horizontal_distance(fall_time, attack_speed, ammo.drag, ammo.mass, ammo.lift);

    const double dx   = target_pos.x - drone_pos.x;
    const double dy   = target_pos.y - drone_pos.y;
    const double dist = std::sqrt(dx * dx + dy * dy);

    DropPoint out{};
    out.horizontal_distance = h_dist;
    out.fall_time           = fall_time;
    if (dist < kEps) {
        out.fire_x = target_pos.x;
        out.fire_y = target_pos.y;
    }
    else {
        // Точка скиду — на відстані H від цілі у напрямку до дрона.
        out.fire_x = target_pos.x - dx / dist * h_dist;
        out.fire_y = target_pos.y - dy / dist * h_dist;
    }
    return out;
}

}  // namespace hw7
