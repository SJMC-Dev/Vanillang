#pragma once

#include "sema/Symbol.hpp"

namespace vnlc {
    template <symbol To, symbol From>
    To* Symbol::cast(From* from) noexcept {
        if (!from) return nullptr;
        const auto inside = [from]() { return from->tag >= To::minTag && from->tag <= To::maxTag; };
        return inside() ? static_cast<To*>(from) : nullptr;
    }
} // namespace vnlc
