#include "patterns/Pattern.h"
#include "patterns/Pattern2A.h"
#include "patterns/Pattern2B.h"
#include "patterns/Pattern2C.h"
#include "patterns/Pattern2D.h"
#include "patterns/Pattern2E.h"
#include "patterns/Pattern2F.h"
#include <stdexcept>
#include <memory>


std::unique_ptr<Pattern> Pattern::create(const Config &cfg) {
    if (cfg.pattern == "2a") {
        return std::make_unique<Pattern2A>();
    } else if (cfg.pattern == "2b") {
        return std::make_unique<Pattern2B>();
    } else if (cfg.pattern == "2c") {
        return std::make_unique<Pattern2C>();
    } else if (cfg.pattern == "2d") {
        return std::make_unique<Pattern2D>();
    } else if (cfg.pattern == "2e") {
        return std::make_unique<Pattern2E>();
    } else if (cfg.pattern == "2f") {
        return std::make_unique<Pattern2F>();
    } else {
        throw std::runtime_error("Unknown pattern type: " + cfg.pattern);
    }
}
