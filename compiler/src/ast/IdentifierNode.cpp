#include "IdentifierNode.hpp"
#include <string>
#include <string_view>
#include <utility>

namespace vnlc {
    IdentifierNode::IdentifierNode(std::string&& identifierString, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc)
        : ASTNode(Tag::IDENTIFIER, firstTokenLoc, lastTokenLoc),
          identifierString(std::move(identifierString)) {}

    std::string_view IdentifierNode::getIdentifierString() const {
        return identifierString;
    }
} // namespace vnlc
