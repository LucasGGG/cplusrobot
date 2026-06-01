#pragma once

#include "../Types.h"

namespace hw8 {

class ITargetProvider {
public:
    virtual int getTargetCount() = 0;
    virtual Target getTarget(int index) = 0;
    virtual ~ITargetProvider() = default;
};

}
