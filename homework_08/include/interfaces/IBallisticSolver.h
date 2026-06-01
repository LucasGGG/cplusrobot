#pragma once

#include "../Types.h"

namespace hw8 {

class IBallisticSolver {
public:
    virtual DropPoint solve(Coord drone_pos, Coord target_pos, double altitude, double attack_speed, const AmmoParams& ammo) = 0;
    virtual ~IBallisticSolver() = default;
};

}
