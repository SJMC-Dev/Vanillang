#include "AstNode.hpp"
#include "common/SourceLocation.hpp"

namespace vnlc {
    AstNode::AstNode(Tag tag, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) : tag(tag) {
        resetLocation(firstTokenLoc, lastTokenLoc);
    }

    const SourceLocation& AstNode::locate() const noexcept {
        return location;
    }

    void AstNode::resetLocation(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept {
        location = {
            .line = firstTokenLoc.line,
            .column = firstTokenLoc.column,
            .offset = firstTokenLoc.offset,
            .length = lastTokenLoc.offset - firstTokenLoc.offset,
        };
    }

    void AstNode::resetLocation(const SourceLocation& location) noexcept {
        this->location = location;
    }
} // namespace vnlc
