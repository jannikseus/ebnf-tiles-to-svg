#pragma once
#include "Pattern.h"

class Pattern2C final : public Pattern {
public:
    void apply(Floor &floor, const Config &config) override;
};
