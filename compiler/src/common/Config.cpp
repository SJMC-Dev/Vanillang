#include "Config.hpp"
#include <string_view>

#define matchRunningMode(mode) \
    case mode:                 \
        return "vnlc::" #mode ""

namespace vnlc {
    std::string_view RunningModeUtil::toString(RunningMode mode) noexcept {
        switch (mode) {
            matchRunningMode(RunningMode::FULL);
            matchRunningMode(RunningMode::LEXEME);
            matchRunningMode(RunningMode::SYNTAX);
            default:
                return "Unknown vnlc::RunningMode";
        }
    }
} // namespace vnlc

#undef matchRunningMode