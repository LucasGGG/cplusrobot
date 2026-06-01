#pragma once

#include "../interfaces/IConfigLoader.h"

#include <string>
#include <unordered_map>

namespace hw8 {

class FileConfigLoader : public IConfigLoader {
public:
    FileConfigLoader(const std::string& config_path, const std::string& ammo_path);

    void load() override;
    MissionConfig getConfig() override;
    AmmoParams getAmmoParams() override;

private:
    std::string config_path_;
    std::string ammo_path_;
    MissionConfig config_{};
    std::unordered_map<std::string, AmmoParams> ammo_catalog_;
    AmmoParams selected_ammo_{};
    bool loaded_ = false;
};

}
