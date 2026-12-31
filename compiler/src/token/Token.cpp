#include "Token.hpp"
#include <string_view>
#include <utility>

namespace vnlc {
    Token::Token(TokenKind kind, std::string_view value, const SourceLocation& location) : kind(kind), value(value), location(location) {}

    TokenKind Token::getKind() const noexcept {
        return kind;
    }

    const SourceLocation& Token::locate() const noexcept {
        return location;
    }

    std::string_view Token::getValue() const noexcept {
        return value;
    }

    bool Token::doesEndWithNewlineOrEof() const noexcept {
        return endsWithNewlineOrEof;
    }

    const std::vector<std::string_view>& Token::getPrevComments() const noexcept {
        return prevComments;
    }

    void Token::setEndsWithNewlineOrEof(bool endsWithNewlineOrEof) noexcept {
        this->endsWithNewlineOrEof = endsWithNewlineOrEof;
    }

    void Token::setPrevComments(std::vector<std::string_view>&& prevComments) noexcept {
        this->prevComments = std::move(prevComments);
    }
} // namespace vnlc