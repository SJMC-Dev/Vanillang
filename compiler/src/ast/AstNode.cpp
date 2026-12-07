#include "AstNode.hpp"
#include "common/SourceLocation.hpp"

namespace vnlc {
    AstNode::AstNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) {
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

    void AstNode::resetLocation(std::size_t offset, std::size_t length, std::size_t line, std::size_t column) noexcept {
        location = {
            .line = line,
            .column = column,
            .offset = offset,
            .length = length,
        };
    }
} // namespace vnlc
