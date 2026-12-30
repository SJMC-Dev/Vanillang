#pragma once

#include "ast/AstNode.hpp"

namespace vnlc {
    template <astNode To, astNode From>
    To* AstNode::cast(From* node) noexcept {
        if (!node) return nullptr;
        const auto inside = [node]() { return node->tag >= To::minTag && node->tag <= To::maxTag; };
        return inside() ? static_cast<To*>(node) : nullptr;
    }

} // namespace vnlc