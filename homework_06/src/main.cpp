#include "ballistics.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

auto main(int argc, char** argv) -> int
{
  if (argc != 2) {
    std::cerr << "usage: ballistics_cli <input_path>\n";
    return 1;
  }

  std::ifstream input(argv[1]);
  if (!input.is_open()) {
    std::cerr << "error: cannot open file " << argv[1] << '\n';
    return 1;
  }

  ballistics::BallisticsInput params{};
  if (!(input >> params.drone_x >> params.drone_y >> params.drone_z >> params.target_x >> params.target_y >> params.attack_speed >> params.acceleration_path >> params.ammo_name)) {
    std::cerr << "error: invalid input format (expected 8 fields)\n";
    return 1;
  }

  try {
    const ballistics::DropSolution solution = ballistics::compute_drop_solution(params);
    std::cout << "fire_x " << solution.fire_x << '\n';
    std::cout << "fire_y " << solution.fire_y << '\n';
    std::cout << "horizontal_distance " << solution.horizontal_distance << '\n';
    std::cout << "fall_time " << solution.fall_time << '\n';
  }
  catch (const ballistics::UnknownAmmoError& e) {
    std::cerr << "error: " << e.what() << '\n';
    return 2;
  }
  catch (const ballistics::BallisticsError& e) {
    std::cerr << "error: " << e.what() << '\n';
    return 3;
  }
  catch (const std::exception& e) {
    std::cerr << "error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}
