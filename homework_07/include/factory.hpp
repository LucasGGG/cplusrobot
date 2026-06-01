#pragma once

#include "ballistic_solver.hpp"
#include "config_loader.hpp"
#include "target_provider.hpp"

#include <string>

namespace hw7 {

enum class SolverType { Analytical };
enum class ProviderType { Json };
enum class LoaderType { File };

IBallisticSolver* createSolver(SolverType type);
ITargetProvider* createProvider(ProviderType type, const std::string& param);
IConfigLoader* createLoader(LoaderType type, const std::string& config_path, const std::string& ammo_path);

}
