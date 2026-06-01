#include "config/FileConfigLoader.h"

#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace hw8 {

FileConfigLoader::FileConfigLoader(const std::string& config_path, const std::string& ammo_path) : config_path_(config_path), ammo_path_(ammo_path)
{
}

void FileConfigLoader::load()
{
    std::ifstream config_in(config_path_);
    if (!config_in.is_open()) {
        throw std::runtime_error("FileConfigLoader: cannot open config " + config_path_);
    }
    nlohmann::json config_doc;
    config_in >> config_doc;

    config_.drone_pos.x = config_doc.at("drone").at("x").get<double>();
    config_.drone_pos.y = config_doc.at("drone").at("y").get<double>();
    config_.altitude = config_doc.at("altitude").get<double>();
    config_.attack_speed = config_doc.at("attack_speed").get<double>();
    config_.hit_radius = config_doc.value("hit_radius", 0.0);
    config_.ammo_name = config_doc.at("ammo").get<std::string>();

    std::ifstream ammo_in(ammo_path_);
    if (!ammo_in.is_open()) {
        throw std::runtime_error("FileConfigLoader: cannot open ammo " + ammo_path_);
    }
    nlohmann::json ammo_doc;
    ammo_in >> ammo_doc;

    ammo_catalog_.clear();
    for (const auto& entry : ammo_doc) {
        AmmoParams params{};
        params.name = entry.at("name").get<std::string>();
        params.mass = entry.at("mass").get<double>();
        params.drag = entry.at("drag").get<double>();
        params.lift = entry.at("lift").get<double>();
        ammo_catalog_.emplace(params.name, params);
    }

    auto it = ammo_catalog_.find(config_.ammo_name);
    if (it == ammo_catalog_.end()) {
        throw std::runtime_error("FileConfigLoader: ammo not found in catalog: " + config_.ammo_name);
    }
    selected_ammo_ = it->second;
    loaded_        = true;
}

MissionConfig FileConfigLoader::getConfig()
{
    if (!loaded_) {
        throw std::runtime_error("FileConfigLoader: getConfig() before load()");
    }
    return config_;
}

AmmoParams FileConfigLoader::getAmmoParams()
{
    if (!loaded_) {
        throw std::runtime_error("FileConfigLoader: getAmmoParams() before load()");
    }
    return selected_ammo_;
}

}