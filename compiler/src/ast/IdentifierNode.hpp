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
        IdentifierNode() = delete;

        IdentifierNode(std::string_view identifierString, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc);

        [[nodiscard]] std::string_view getIdentifierString() const;
    };
} // namespace vnlc
