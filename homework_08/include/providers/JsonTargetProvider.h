#pragma once

#include "../interfaces/ITargetProvider.h"

#include <string>
#include <vector>

namespace hw8 {

class JsonTargetProvider : public ITargetProvider {
public:
    explicit JsonTargetProvider(const std::string& path);

    int getTargetCount() override;
    Target getTarget(int index) override;

private:
    std::vector<Target> targets_;
};

}
