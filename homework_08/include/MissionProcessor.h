#pragma once

#include "interfaces/IBallisticSolver.h"
#include "interfaces/IConfigLoader.h"
#include "interfaces/ITargetProvider.h"

#include <string>

namespace hw8 {

class MissionProcessor {
public:
    MissionProcessor(ITargetProvider* targets, IBallisticSolver* solver, IConfigLoader* loader);

    void init(const std::string& config_source);
    bool hasNext();
    DropPoint step();
    void reset();
    void changeSolver(IBallisticSolver* new_solver);

private:
    ITargetProvider* targets_;
    IBallisticSolver* solver_;
    IConfigLoader* loader_;
    MissionConfig config_{};
    AmmoParams ammo_{};
    int current_idx_ = 0;
    bool initialized_ = false;
};

}
