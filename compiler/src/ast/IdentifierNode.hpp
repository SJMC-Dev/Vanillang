#pragma once

#include "ast/ASTNode.hpp"
#include "common/SourceLocation.hpp"
#include <string>
#include <string_view>

namespace vnlc {
    class IdentifierNode : public ASTNode { // also includes generalized identifier if needed
    private:
        std::string identifierString;

    public:
        static constexpr Tag minTag = Tag::IDENTIFIER;
        static constexpr Tag maxTag = Tag::IDENTIFIER;

        IdentifierNode() = delete;

        IdentifierNode(std::string&& identifierString, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc);

        [[nodiscard]] std::string_view getIdentifierString() const;
    };
} // namespace vnlc
