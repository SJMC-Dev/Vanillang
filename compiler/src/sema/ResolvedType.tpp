#pragma once

#include "sema/ResolvedType.hpp"

namespace vnlc {
    template <resolvedType To, resolvedType From>
    To* ResolvedType::cast(From* from) noexcept {
        if (!from) return nullptr;
        return from->tag == To::classTag ? static_cast<To*>(from) : nullptr;
    }
} // namespace vnlc
