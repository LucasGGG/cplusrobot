#pragma once

#include "types.hpp"

#include <string>
#include <vector>

namespace hw7 {

// Абстрактний провайдер цілей. Викликаючий код працює лише з цим інтерфейсом
// і не знає, чи дані прийшли з JSON-файлу, з мережевого стріму чи з мок-генератора.
class ITargetProvider {
public:
    virtual int    getTargetCount() = 0;
    virtual Target getTarget(int index) = 0;
    virtual ~ITargetProvider() {}
};

// Конкретна реалізація: читає цілі з JSON-файлу при конструюванні.
class JsonTargetProvider : public ITargetProvider {
public:
    explicit JsonTargetProvider(const std::string& path);
    int    getTargetCount() override;
    Target getTarget(int index) override;

private:
    std::vector<Target> targets_;
};

}  // namespace hw7
