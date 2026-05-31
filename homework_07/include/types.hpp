#pragma once

#include <string>

namespace hw7 {

// Спільні типи для всіх компонентів ДЗ 7.
//
// Намір: інтерфейси (ITargetProvider, IBallisticSolver, IConfigLoader)
// оперують саме цими структурами — щоб реалізації не мали залежностей
// одна від одної і могли мінятися через фабрику.

// Двовимірна координата у метрах.
struct Coord {
    double x = 0.0;
    double y = 0.0;
};

// Один боєприпас із таблиці.
struct AmmoParams {
    std::string name;
    double mass = 0.0;  // маса (кг)
    double drag = 0.0;  // коефіцієнт опору
    double lift = 0.0;  // коефіцієнт підйому
};

// Параметри місії з config.json (без ammo — окремо).
struct MissionConfig {
    Coord drone_pos;       // початкова позиція дрона
    double altitude = 0.0; // висота дрона над землею (м)
    double attack_speed = 0.0;
    double hit_radius = 0.0;
    std::string ammo_name; // ім'я для пошуку у таблиці боєприпасів
};

// Одна ціль: id для відстеження, поточна позиція, швидкість.
struct Target {
    int id = 0;
    Coord position;
    Coord velocity;  // vx, vy у м/с
};

// Результат балістичного розрахунку для однієї цілі.
struct DropPoint {
    double fire_x = 0.0;
    double fire_y = 0.0;
    double horizontal_distance = 0.0;
    double fall_time = 0.0;
};

}  // namespace hw7
