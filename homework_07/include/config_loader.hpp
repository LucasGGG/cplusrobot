#pragma once

#include "types.hpp"

#include <string>

namespace hw7 {

class IConfigLoader {
public:
    virtual void load() = 0;
    virtual MissionConfig getConfig() = 0;
    virtual AmmoParams getAmmoParams() = 0;
    virtual ~IConfigLoader() {}
};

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
    AmmoParams ammo_{};
    bool loaded_ = false;
};

}
