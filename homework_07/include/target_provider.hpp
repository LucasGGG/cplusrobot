#pragma once

#include "types.hpp"

#include <string>
#include <vector>

namespace hw7 {

class ITargetProvider {
public:
    virtual int getTargetCount() = 0;
    virtual Target getTarget(int index) = 0;
    virtual ~ITargetProvider() {}
};


class JsonTargetProvider: public ITargetProvider {
public:
    explicit JsonTargetProvider(const std::string& path);
    int getTargetCount() override;
    Target getTarget(int index) override;

private:
    std::vector<Target> targets_;
};

}
