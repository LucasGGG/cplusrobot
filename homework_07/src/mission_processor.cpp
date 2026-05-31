#include "mission_processor.hpp"

#include <stdexcept>

namespace hw7 {

MissionProcessor::MissionProcessor(ITargetProvider* targets, IBallisticSolver* solver, IConfigLoader* loader)
  : targets_(targets), solver_(solver), loader_(loader)
{
    if (!targets_ || !solver_ || !loader_) {
        throw std::runtime_error("MissionProcessor: null component passed to constructor");
    }
}

void MissionProcessor::init(const std::string& /*config_source*/)
{
    // config_source ігнорується — реальне джерело вже інкапсульоване у loader.
    // Аргумент лишається у сигнатурі для відповідності ТЗ.
    loader_->load();
    config_      = loader_->getConfig();
    ammo_        = loader_->getAmmoParams();
    current_idx_ = 0;
    initialized_ = true;
}

bool MissionProcessor::hasNext()
{
    if (!initialized_) {
        return false;
    }
    return current_idx_ < targets_->getTargetCount();
}

DropPoint MissionProcessor::step()
{
    if (!initialized_) {
        throw std::runtime_error("MissionProcessor: step() before init()");
    }
    if (!hasNext()) {
        throw std::runtime_error("MissionProcessor: step() with no remaining targets");
    }

    const Target target = targets_->getTarget(current_idx_);
    const DropPoint dp  = solver_->solve(config_.drone_pos, target.position, config_.altitude,
                                         config_.attack_speed, ammo_);
    ++current_idx_;
    return dp;
}

void MissionProcessor::reset()
{
    current_idx_ = 0;
}

void MissionProcessor::changeSolver(IBallisticSolver* new_solver)
{
    if (!new_solver) {
        throw std::runtime_error("MissionProcessor: changeSolver(nullptr)");
    }
    solver_ = new_solver;
}

}  // namespace hw7
