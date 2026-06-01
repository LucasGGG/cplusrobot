#pragma once

#include "../interfaces/IBallisticSolver.h"
#include "../interfaces/IConfigLoader.h"
#include "../interfaces/ITargetProvider.h"

#include <string>

namespace hw8 {

enum class SolverType { Analytical };
enum class ProviderType { Json };
enum class LoaderType { File };

IBallisticSolver* createSolver(SolverType type);
ITargetProvider* createProvider(ProviderType type, const std::string& param);
IConfigLoader* createLoader(LoaderType type, const std::string& config_path, const std::string& ammo_path);

}
