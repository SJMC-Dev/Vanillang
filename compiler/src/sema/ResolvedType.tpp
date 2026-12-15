#pragma once

#include "sema/ResolvedType.hpp"

namespace vnlc {
    template <resolvedType To, resolvedType From>
    To* ResolvedType::cast(From* from) noexcept {
        if (!from) return nullptr;
        const auto inside = [from]() { return from->tag >= To::minTag && from->tag <= To::maxTag; };
        return inside() ? static_cast<To*>(from) : nullptr;
    }
} // namespace vnlc
