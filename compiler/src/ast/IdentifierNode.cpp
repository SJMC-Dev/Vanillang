#include "IdentifierNode.hpp"
#include <string_view>

namespace vnlc {
    IdentifierNode::IdentifierNode(std::string_view identifierString, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc)
        : AstNode(Tag::IDENTIFIER, firstTokenLoc, lastTokenLoc),
          identifierString(identifierString) {}

    std::string_view IdentifierNode::getIdentifierString() const {
        return identifierString;
    }
} // namespace vnlc
