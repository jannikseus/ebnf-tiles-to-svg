#pragma once
#include "Pattern.h"

class Pattern1B final : public Pattern {
public:
    void apply(Floor &floor, const Config &config) override;
};
