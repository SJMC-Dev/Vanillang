#pragma once

#include "sema/Symbol.hpp"

namespace vnlc {
    template <symbol To, symbol From>
    To* Symbol::cast(From* from) noexcept {
        if (!from) return nullptr;
        return from->tag == To::classTag ? static_cast<To*>(from) : nullptr;
    }
} // namespace vnlc
