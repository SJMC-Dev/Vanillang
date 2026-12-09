#pragma once

#include "ast/AstNode.hpp"
#include "common/SourceLocation.hpp"
#include <string>
#include <string_view>

namespace vnlc {
    class IdentifierNode : public AstNode { // also includes generalized identifier if needed
    private:
        std::string identifierString;

    public:
        static constexpr Tag minTag = Tag::IDENTIFIER;
        static constexpr Tag maxTag = Tag::IDENTIFIER;

        IdentifierNode() = delete;

        IdentifierNode(std::string_view identifierString, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc);

        [[nodiscard]] std::string_view getIdentifierString() const;
    };
} // namespace vnlc
