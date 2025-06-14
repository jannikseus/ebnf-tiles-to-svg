#pragma once
#include "Pattern.h"

class Pattern1C final : public Pattern {
public:
    void apply(Floor &floor, const Config &config) override;
};
