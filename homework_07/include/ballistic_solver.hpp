#pragma once

#include "types.hpp"

namespace hw7 {

// Абстрактний solver: бере позицію дрона, позицію цілі, висоту, швидкість
// атаки та параметри боєприпасу — повертає точку скиду.
//
// Інша реалізація (наприклад, TableSolver на основі прекомпільованої таблиці)
// зможе підмінити цю без зміни користувачів інтерфейсу.
class IBallisticSolver {
public:
    virtual DropPoint solve(Coord drone_pos, Coord target_pos, double altitude, double attack_speed,
                            const AmmoParams& ammo) = 0;
    virtual ~IBallisticSolver() {}
};

// Аналітична реалізація через метод Кардано + ряд до t^5 (формула з ДЗ 1).
class AnalyticalSolver : public IBallisticSolver {
public:
    DropPoint solve(Coord drone_pos, Coord target_pos, double altitude, double attack_speed,
                    const AmmoParams& ammo) override;
};

}  // namespace hw7
