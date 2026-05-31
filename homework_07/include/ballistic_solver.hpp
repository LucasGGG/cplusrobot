#pragma once

#include "types.hpp"

namespace hw7 {

class IBallisticSolver {
public:
    virtual DropPoint solve(Coord drone_pos, Coord target_pos, double altitude, double attack_speed, const AmmoParams& ammo) = 0;
    virtual ~IBallisticSolver() {}
};

class AnalyticalSolver : public IBallisticSolver {
public:
    DropPoint solve(Coord drone_pos, Coord target_pos, double altitude, double attack_speed, const AmmoParams& ammo) override;
};

}
