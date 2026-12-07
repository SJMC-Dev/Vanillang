#pragma once

#include "common/SourceLocation.hpp"

namespace vnlc {
    class AstNode {
    protected:
        SourceLocation location;

        // lastTokenLoc is the location of the following token after the end of this node
        AstNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc);

    public:
        AstNode() = delete;

        [[nodiscard]] const SourceLocation& locate() const noexcept;

        void resetLocation(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;
        void resetLocation(std::size_t offset, std::size_t length, std::size_t line, std::size_t column) noexcept;

        virtual ~AstNode() = default;
    };
} // namespace vnlc
