#pragma once

#include "ballistic_solver.hpp"
#include "config_loader.hpp"
#include "target_provider.hpp"

#include <string>

namespace hw7 {

// Фабрика повертає вказівник на інтерфейс — викликаючий код не знає, який
// саме конкретний клас стоїть за ним. Коли з'являться нові реалізації
// (TableSolver, SerialTargetProvider, NetConfigLoader), достатньо додати
// один case у відповідну create*-функцію — main() не зміниться.
//
// Власник пам'яті — викликач: він має зробити delete після завершення.

enum class SolverType   { Analytical };
enum class ProviderType { Json };
enum class LoaderType   { File };

IBallisticSolver* createSolver(SolverType type);
ITargetProvider*  createProvider(ProviderType type, const std::string& param);
IConfigLoader*    createLoader(LoaderType type, const std::string& config_path, const std::string& ammo_path);

}  // namespace hw7
