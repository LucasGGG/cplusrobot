#include "config_loader.hpp"

#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace hw7 {

FileConfigLoader::FileConfigLoader(const std::string& config_path, const std::string& ammo_path)
  : config_path_(config_path), ammo_path_(ammo_path)
{
}

void FileConfigLoader::load()
{
    // 1) Читаємо config.json — параметри місії.
    std::ifstream config_in(config_path_);
    if (!config_in.is_open()) {
        throw std::runtime_error("FileConfigLoader: cannot open config " + config_path_);
    }
    nlohmann::json config_doc;
    config_in >> config_doc;

    config_.drone_pos.x  = config_doc.at("drone").at("x").get<double>();
    config_.drone_pos.y  = config_doc.at("drone").at("y").get<double>();
    config_.altitude     = config_doc.at("altitude").get<double>();
    config_.attack_speed = config_doc.at("attack_speed").get<double>();
    config_.hit_radius   = config_doc.value("hit_radius", 0.0);
    config_.ammo_name    = config_doc.at("ammo").get<std::string>();

    // 2) Читаємо ammo.json і шукаємо потрібний боєприпас за іменем.
    std::ifstream ammo_in(ammo_path_);
    if (!ammo_in.is_open()) {
        throw std::runtime_error("FileConfigLoader: cannot open ammo " + ammo_path_);
    }
    nlohmann::json ammo_doc;
    ammo_in >> ammo_doc;

    bool found = false;
    for (const auto& entry : ammo_doc) {
        if (entry.at("name").get<std::string>() == config_.ammo_name) {
            ammo_.name = config_.ammo_name;
            ammo_.mass = entry.at("mass").get<double>();
            ammo_.drag = entry.at("drag").get<double>();
            ammo_.lift = entry.at("lift").get<double>();
            found = true;
            break;
        }
    }
    if (!found) {
        throw std::runtime_error("FileConfigLoader: ammo not found in table: " + config_.ammo_name);
    }

    loaded_ = true;
}

MissionConfig FileConfigLoader::getConfig()
{
    if (!loaded_) {
        throw std::runtime_error("FileConfigLoader: getConfig() called before load()");
    }
    return config_;
}

AmmoParams FileConfigLoader::getAmmoParams()
{
    if (!loaded_) {
        throw std::runtime_error("FileConfigLoader: getAmmoParams() called before load()");
    }
    return ammo_;
}

}  // namespace hw7
