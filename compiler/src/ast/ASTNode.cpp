#include "ASTNode.hpp"
#include "common/SourceLocation.hpp"

namespace vnlc {
    ASTNode::ASTNode(Tag tag, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) : tag(tag) {
        resetLocation(firstTokenLoc, lastTokenLoc);
    }

    const SourceLocation& ASTNode::locate() const noexcept {
        return location;
    }

    void ASTNode::resetLocation(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept {
        location = {
            .line = firstTokenLoc.line,
            .column = firstTokenLoc.column,
            .offset = firstTokenLoc.offset,
            .length = lastTokenLoc.offset - firstTokenLoc.offset,
        };
    }

    void ASTNode::resetLocation(const SourceLocation& location) noexcept {
        this->location = location;
    }
} // namespace vnlc
