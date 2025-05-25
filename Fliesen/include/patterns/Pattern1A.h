#pragma once
#include "Pattern.h"

class Pattern1A final : public Pattern {
public:
    void apply(Floor &floor, const Config &cfg) override;
};
