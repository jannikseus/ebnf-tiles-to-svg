#include "patterns/Pattern.h"
#include "patterns/Pattern2A.h"
#include "patterns/Pattern2B.h"
#include "patterns/Pattern2C.h"
#include "patterns/Pattern2D.h"
#include "patterns/Pattern2E.h"
#include "patterns/Pattern2F.h"
#include "patterns/Pattern1A.h"
#include "patterns/Pattern1B.h"
#include "patterns/Pattern1C.h"
#include "patterns/Pattern1D.h"
#include <stdexcept>
#include <memory>

std::unique_ptr<Pattern> Pattern::create(const Config &cfg) {
    switch (cfg.pattern) {
        case PatternType::PATTERN_1A:
            return std::make_unique<Pattern1A>();
            break;
        case PatternType::PATTERN_1B:
            return std::make_unique<Pattern1B>();
            break;
        case PatternType::PATTERN_1C:
            return std::make_unique<Pattern1C>();
            break;
        case PatternType::PATTERN_1D:
            return std::make_unique<Pattern1D>();
            break;
        case PatternType::PATTERN_2A:
            return std::make_unique<Pattern2A>();
            break;
        case PatternType::PATTERN_2B:
            return std::make_unique<Pattern2B>();
            break;
        case PatternType::PATTERN_2C:
            return std::make_unique<Pattern2C>();
            break;
        case PatternType::PATTERN_2D:
            return std::make_unique<Pattern2D>();
            break;
        case PatternType::PATTERN_2E:
            return std::make_unique<Pattern2E>();
            break;
        case PatternType::PATTERN_2F:
            return std::make_unique<Pattern2F>();
            break;
        default:
            throw std::runtime_error("Unknown pattern type.");
    }
    /*if (cfg.pattern == "2a") {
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
    } else if (cfg.pattern == "1a") {
        return std::make_unique<Pattern1A>();
    } else if (cfg.pattern == "1b") {
        return std::make_unique<Pattern1B>();
    } else if (cfg.pattern == "1c") {
        return std::make_unique<Pattern1C>();
    } else if (cfg.pattern == "1d") {
        return std::make_unique<Pattern1D>();
    } else {
        throw std::runtime_error("Unknown pattern type: " + cfg.pattern);
    }*/
}
