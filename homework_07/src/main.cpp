#include "factory.hpp"
#include "mission_processor.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

// Демонстрація патернів Стратегія + Фабрика з ДЗ 7.
//
// main() знає лише інтерфейси (ITargetProvider, IBallisticSolver, IConfigLoader)
// і фабричні функції. Конкретні класи (JsonTargetProvider, AnalyticalSolver,
// FileConfigLoader) тут не згадуються — це і є суть розділення.

namespace {

constexpr const char* kDefaultConfig  = "homework_07/data/config.json";
constexpr const char* kDefaultAmmo    = "homework_07/data/ammo.json";
constexpr const char* kDefaultTargets = "homework_07/data/targets.json";

}  // namespace

int main(int argc, char** argv)
{
    using namespace hw7;

    const std::string config_path  = (argc > 1) ? argv[1] : kDefaultConfig;
    const std::string ammo_path    = (argc > 2) ? argv[2] : kDefaultAmmo;
    const std::string targets_path = (argc > 3) ? argv[3] : kDefaultTargets;

    // 1) Створюємо компоненти через фабрику — main не знає, що це за конкретні класи.
    ITargetProvider*  targets = nullptr;
    IBallisticSolver* solver  = nullptr;
    IConfigLoader*    loader  = nullptr;

    int exit_code = 0;
    try {
        targets = createProvider(ProviderType::Json, targets_path);
        solver  = createSolver(SolverType::Analytical);
        loader  = createLoader(LoaderType::File, config_path, ammo_path);

        // 2) Збираємо координатора і ініціалізуємо.
        MissionProcessor mission(targets, solver, loader);
        mission.init(config_path);

        std::cout << "Targets loaded: " << targets->getTargetCount() << '\n';

        // 3) Покрокова обробка усіх цілей через інтерфейс.
        int idx = 0;
        while (mission.hasNext()) {
            const DropPoint dp = mission.step();
            std::cout << "Target #" << idx++ << "  fire=(" << dp.fire_x << ", " << dp.fire_y
                      << ")  H=" << dp.horizontal_distance << "  T=" << dp.fall_time << '\n';
        }

        // 4) Демонстрація reset() — повторити з того самого старту.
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

    // 5) Очистка — фабрика повернула сирі вказівники, тому ми відповідаємо за delete.
    delete targets;
    delete solver;
    delete loader;
    return exit_code;
}
