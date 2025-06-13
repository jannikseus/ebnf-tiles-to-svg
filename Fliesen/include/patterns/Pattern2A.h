#pragma once
#include "Pattern.h"

class Pattern2A final : public Pattern {
public:
    void apply(Floor &floor, const Config &config) override;
};
