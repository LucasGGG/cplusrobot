#pragma once

#include <stdexcept>
#include <string>

namespace ballistics {

// Вхідні параметри для одного балістичного розрахунку. Координати, висота і
// швидкість — у СІ (метри, м/с). ammo_name шукається у внутрішній таблиці
// боєприпасів (див. ballistics.cpp).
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

// Результат балістичного розрахунку:
//   * fire_x, fire_y — точка скиду (де дрон має бути в момент пуску бомби);
//   * horizontal_distance — H, скільки бомба пролетить горизонтально;
//   * fall_time — T, скільки летітиме до удару.
struct DropSolution {
  double fire_x;
  double fire_y;
  double horizontal_distance;
  double fall_time;
};

// Параметри одного типу боєприпасу: маса, аеродинамічний опір, підйом.
struct AmmoParams {
  std::string name;
  double mass;
  double drag;
  double lift;
};

// Кидається, коли ammo_name не знайдено у внутрішній таблиці. Окремий тип
// помилки — щоб у тестах і у CLI можна було відрізняти "невідомий боєприпас"
// від інших проблем (наприклад, поганий вхідний файл).
class UnknownAmmoError : public std::runtime_error {
public:
  explicit UnknownAmmoError(const std::string& name)
    : std::runtime_error("unknown ammo: " + name)
  {
  }
};

// Загальна помилка моделі: висота <= 0, неможливість розв'язати кубічне
// рівняння часу падіння тощо. Дає контрольоване завершення замість падіння.
class BallisticsError : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

// Повертає параметри боєприпасу за ім'ям; кидає UnknownAmmoError, якщо немає.
auto find_ammo(const std::string& name) -> const AmmoParams&;

// Головний публічний API: рахує точку скиду, горизонтальну дистанцію та час
// падіння для заданого вхідного сценарію. Кидає BallisticsError на
// неможливих геометріях і UnknownAmmoError на невідомому боєприпасі.
auto compute_drop_solution(const BallisticsInput& input) -> DropSolution;

}  // namespace ballistics
