#include "factory.hpp"

#include <stdexcept>

namespace hw7 {

IBallisticSolver* createSolver(SolverType type)
{
    switch (type) {
        case SolverType::Analytical:
            return new AnalyticalSolver();
    }
    throw std::runtime_error("createSolver: unknown SolverType");
}

ITargetProvider* createProvider(ProviderType type, const std::string& param)
{
    switch (type) {
        case ProviderType::Json:
            return new JsonTargetProvider(param);
    }
    throw std::runtime_error("createProvider: unknown ProviderType");
}

IConfigLoader* createLoader(LoaderType type, const std::string& config_path, const std::string& ammo_path)
{
    switch (type) {
        case LoaderType::File:
            return new FileConfigLoader(config_path, ammo_path);
    }
    throw std::runtime_error("createLoader: unknown LoaderType");
}

}  // namespace hw7
