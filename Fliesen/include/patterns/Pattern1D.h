#pragma once
#include "Pattern.h"

class Pattern1D final : public Pattern {
public:
    void apply(Floor &floor, const Config &config) override;
};
