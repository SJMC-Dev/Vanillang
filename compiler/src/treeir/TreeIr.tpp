#pragma once

#include "TreeIr.hpp"

namespace vnlc {
    template <treeIr To, treeIr From>
    To* TreeIr::cast(From* from) noexcept {
        if (!from) return nullptr;
        const auto inside = [from]() { return from->tag >= To::minTag && from->tag <= To::maxTag; };
        return inside() ? static_cast<To*>(from) : nullptr;
    }
} // namespace vnlc