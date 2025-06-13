#pragma once
#include "Pattern.h"

class Pattern2D final : public Pattern {
public:
    void apply(Floor &floor, const Config &config) override;
};
