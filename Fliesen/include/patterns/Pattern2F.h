#pragma once
#include "Pattern.h"

class Pattern2F final : public Pattern {
public:
    void apply(Floor &floor, const Config &config) override;
};
