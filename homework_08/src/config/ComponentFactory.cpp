#include "config/ComponentFactory.h"

#include "config/FileConfigLoader.h"
#include "providers/JsonTargetProvider.h"
#include "solvers/AnalyticalSolver.h"

#include <functional>
#include <stdexcept>
#include <unordered_map>

namespace hw8 {

IBallisticSolver* createSolver(SolverType type)
{
    static const std::unordered_map<SolverType, std::function<IBallisticSolver*()>> kRegistry = {{ SolverType::Analytical, []() -> IBallisticSolver* { return new AnalyticalSolver(); } },
    };
    auto it = kRegistry.find(type);
    if (it == kRegistry.end()) {
        throw std::runtime_error("createSolver: unknown SolverType");
    }
    return it->second();
}

ITargetProvider* createProvider(ProviderType type, const std::string& param)
{
    static const std::unordered_map<ProviderType, std::function<ITargetProvider*(const std::string&)>> kRegistry = { { ProviderType::Json, [](const std::string& p) -> ITargetProvider* { return new JsonTargetProvider(p); } },
    };
    auto it = kRegistry.find(type);
    if (it == kRegistry.end()) {
        throw std::runtime_error("createProvider: unknown ProviderType");
    }
    return it->second(param);
}

IConfigLoader* createLoader(LoaderType type, const std::string& config_path, const std::string& ammo_path)
{
    static const std::unordered_map<LoaderType, std::function<IConfigLoader*(const std::string&, const std::string&)>>
      kRegistry = {
          { LoaderType::File,
            [](const std::string& cfg, const std::string& ammo) -> IConfigLoader* {
                return new FileConfigLoader(cfg, ammo);
            } },
      };
    auto it = kRegistry.find(type);
    if (it == kRegistry.end()) {
        throw std::runtime_error("createLoader: unknown LoaderType");
    }
    return it->second(config_path, ammo_path);
}

}