#pragma once

#include "ballistic_solver.hpp"
#include "config_loader.hpp"
#include "target_provider.hpp"

#include <string>

namespace hw7 {

// Координатор місії — приймає три компоненти через вказівники на інтерфейси
// (патерн Стратегія). Логіка ітерації не знає конкретні класи реалізацій.
//
// changeSolver(...) демонструє, що стратегію (наприклад, solver) можна
// підмінити "на льоту" без зміни решти стану.
class MissionProcessor {
public:
    MissionProcessor(ITargetProvider* targets, IBallisticSolver* solver, IConfigLoader* loader);

    void      init(const std::string& config_source);
    bool      hasNext();
    DropPoint step();
    void      reset();
    void      changeSolver(IBallisticSolver* new_solver);

private:
    ITargetProvider*  targets_;
    IBallisticSolver* solver_;
    IConfigLoader*    loader_;
    MissionConfig     config_{};
    AmmoParams        ammo_{};
    int               current_idx_ = 0;
    bool              initialized_ = false;
};

}  // namespace hw7
