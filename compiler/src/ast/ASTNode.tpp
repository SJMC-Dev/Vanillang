#pragma once

#include "ast/ASTNode.hpp"

namespace vnlc {
    template <astNode To, astNode From>
    To* ASTNode::cast(From* node) noexcept {
        if (!node) return nullptr;
        const auto inside = [node]() { return node->tag >= To::minTag && node->tag <= To::maxTag; };
        return inside() ? static_cast<To*>(node) : nullptr;
    }

} // namespace vnlc