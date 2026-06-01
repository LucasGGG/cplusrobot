#pragma once

#include "../interfaces/IBallisticSolver.h"

namespace hw8 {

// Аналітичний solver — Кардано + ряд за степенями t до t^5 (формула з ДЗ 1).
class AnalyticalSolver : public IBallisticSolver {
public:
    DropPoint solve(Coord drone_pos, Coord target_pos, double altitude, double attack_speed,
                    const AmmoParams& ammo) override;
};

}  // namespace hw8
