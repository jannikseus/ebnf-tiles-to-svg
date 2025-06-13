#pragma once
#include <memory>

#include "Floor.h"
#include "Config.h"

class Pattern {
public:
    virtual ~Pattern() = default;
    virtual void apply(Floor &floor, const Config &cfg) = 0;

    static std::unique_ptr<Pattern> create(const Config &config);
};
