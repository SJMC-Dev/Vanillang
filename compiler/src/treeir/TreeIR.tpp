#pragma once

#include "TreeIR.hpp"

namespace vnlc {
    template <treeIR To, treeIR From>
    To* TreeIR::cast(From* from) noexcept {
        if (!from) return nullptr;
        const auto inside = [from]() { return from->tag >= To::minTag && from->tag <= To::maxTag; };
        return inside() ? static_cast<To*>(from) : nullptr;
    }
} // namespace vnlc