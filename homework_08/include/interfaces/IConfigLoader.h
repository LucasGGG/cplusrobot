#pragma once

#include "../Types.h"

namespace hw8 {

class IConfigLoader {
public:
    virtual void load() = 0;
    virtual MissionConfig getConfig() = 0;
    virtual AmmoParams getAmmoParams() = 0;
    virtual ~IConfigLoader() = default;
};

}
