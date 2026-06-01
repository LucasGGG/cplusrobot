#include "MissionProcessor.h"
#include "config/ComponentFactory.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

constexpr const char* kDefaultConfig = "homework_08/data/config.json";
constexpr const char* kDefaultAmmo = "homework_08/data/ammo.json";
constexpr const char* kDefaultTargets = "homework_08/data/targets.json";

}

int main(int argc, char** argv)
{
    using namespace hw8;

    const std::vector<std::string> args(argv, argv + argc);
    const std::string config_path = (args.size() > 1) ? args[1] : kDefaultConfig;
    const std::string ammo_path = (args.size() > 2) ? args[2] : kDefaultAmmo;
    const std::string targets_path = (args.size() > 3) ? args[3] : kDefaultTargets;

    ITargetProvider* targets = nullptr;
    IBallisticSolver* solver = nullptr;
    IConfigLoader* loader = nullptr;

    int exit_code = 0;
    try {
        targets = createProvider(ProviderType::Json, targets_path);
        solver = createSolver(SolverType::Analytical);
        loader = createLoader(LoaderType::File, config_path, ammo_path);

        MissionProcessor mission(targets, solver, loader);
        mission.init(config_path);

        std::cout << "Targets loaded: " << targets->getTargetCount() << '\n';

        int idx = 0;
        while (mission.hasNext()) {
            const DropPoint dp = mission.step();
            std::cout << "Target #" << idx++ << "  fire=(" << dp.fire_x << ", " << dp.fire_y << ")  H=" << dp.horizontal_distance << "  T=" << dp.fall_time << '\n';
        }

        std::cout << "--- reset and re-run first target ---\n";
        mission.reset();
        if (mission.hasNext()) {
            const DropPoint dp = mission.step();
            std::cout << "Target #0 (rerun)  fire=(" << dp.fire_x << ", " << dp.fire_y << ")\n";
        }
    }
    catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        exit_code = 1;
    }

    delete targets;
    delete solver;
    delete loader;
    return exit_code;
}
