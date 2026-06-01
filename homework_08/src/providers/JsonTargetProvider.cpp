#include "providers/JsonTargetProvider.h"

#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace hw8 {

JsonTargetProvider::JsonTargetProvider(const std::string& path)
{
    std::ifstream input(path);
    if (!input.is_open()) {
        throw std::runtime_error("JsonTargetProvider: cannot open " + path);
    }
    nlohmann::json doc;
    input >> doc;

    const auto& items = doc.at("targets");
    targets_.reserve(items.size());

    int next_id = 0;
    
    for (const auto& item : items) {
        Target t{};
        t.id = item.value("id", next_id++);
        t.position.x = item.at("x").get<double>();
        t.position.y = item.at("y").get<double>();
        t.velocity.x = item.value("vx", 0.0);
        t.velocity.y = item.value("vy", 0.0);
        targets_.push_back(t);
    }
}

int JsonTargetProvider::getTargetCount()
{
    return static_cast<int>(targets_.size());
}

Target JsonTargetProvider::getTarget(int index)
{
    if (index < 0 || index >= static_cast<int>(targets_.size())) {
        throw std::out_of_range("JsonTargetProvider: target index out of range");
    }
    return targets_.at(index);
}

}  // namespace hw8
