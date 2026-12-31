#pragma once

#include "Core.hpp"
#include <string_view>

#define VNLC_MATCH_RUNNING_MODE(mode) \
    case mode:                        \
        return "vnlc::" #mode ""

namespace vnlc {
    constexpr std::string_view RunningModeUtil::toString(RunningMode mode) noexcept {
        switch (mode) {
            VNLC_MATCH_RUNNING_MODE(RunningMode::FULL);
            VNLC_MATCH_RUNNING_MODE(RunningMode::LEXEME);
            VNLC_MATCH_RUNNING_MODE(RunningMode::SYNTAX);
            VNLC_MATCH_RUNNING_MODE(RunningMode::SEMANTIC);
            VNLC_MATCH_RUNNING_MODE(RunningMode::INSTIR);
            default:
                return "Unknown vnlc::RunningMode";
        }
    }
} // namespace vnlc

#undef VNLC_MATCH_RUNNING_MODE