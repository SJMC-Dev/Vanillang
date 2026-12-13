#include "Token.hpp"
#include <array>
#include <span>
#include <string_view>
#include <utility>

#define matchTokenKind(kind) \
    case kind:               \
        return "vnlc::" #kind ""

namespace vnlc {
    namespace {
        constexpr auto keywordTable = std::to_array<std::pair<std::string_view, TokenKind>>({
            { "let", TokenKind::LET },
            { "const", TokenKind::CONST_KEYWORD },
            { "func", TokenKind::FUNC },
            { "return", TokenKind::RETURN },
            { "if", TokenKind::IF },
            { "else", TokenKind::ELSE },
            { "for", TokenKind::FOR },
            { "while", TokenKind::WHILE },
            { "label", TokenKind::LABEL },
            { "break", TokenKind::BREAK },
            { "continue", TokenKind::CONTINUE },
            { "switch", TokenKind::SWITCH },
            { "case", TokenKind::CASE },
            { "default", TokenKind::DEFAULT },
            { "when", TokenKind::WHEN },
            { "try", TokenKind::TRY },
            { "callee", TokenKind::CALLEE },
            { "in", TokenKind::IN_KEYWORD },
            { "reload", TokenKind::RELOAD },
            { "init", TokenKind::INIT },
            { "command", TokenKind::COMMAND },
            { "int", TokenKind::INT_TYPE },
            { "long", TokenKind::LONG_TYPE },
            { "float", TokenKind::FLOAT_TYPE },
            { "double", TokenKind::DOUBLE_TYPE },
            { "bool", TokenKind::BOOL_TYPE },
            { "string", TokenKind::STRING_TYPE },
            { "list", TokenKind::LIST_TYPE },
            { "dict", TokenKind::DICT_TYPE },
            { "class", TokenKind::CLASS },
            { "struct", TokenKind::STRUCT },
            { "interface", TokenKind::INTERFACE },
            { "type", TokenKind::TYPE },
            { "enum", TokenKind::ENUM },
            { "opaque", TokenKind::OPAQUE },
            { "extends", TokenKind::EXTENDS },
            { "implements", TokenKind::IMPLEMENTS },
            { "this", TokenKind::THIS },
            { "super", TokenKind::SUPER },
            { "private", TokenKind::PRIVATE },
            { "protected", TokenKind::PROTECTED },
            { "public", TokenKind::PUBLIC },
            { "static", TokenKind::STATIC },
            { "instanceof", TokenKind::INSTANCEOF },
            { "final", TokenKind::FINAL },
            { "override", TokenKind::OVERRIDE },
            { "none", TokenKind::NONE },
            { "op", TokenKind::OP },
            { "void", TokenKind::VOID_KEYWORD },
            { "weak", TokenKind::WEAK },
            { "true", TokenKind::TRUE_LITERAL },
            { "false", TokenKind::FALSE_LITERAL },
            { "import", TokenKind::IMPORT },
            { "as", TokenKind::AS },
            { "self", TokenKind::SELF },
            { "metadata", TokenKind::METADATA },
            { "export", TokenKind::EXPORT },
            { "async", TokenKind::ASYNC },
            { "await", TokenKind::AWAIT },
            { "yield", TokenKind::YIELD },
            { "from", TokenKind::FROM },
            { "abstract", TokenKind::ABSTRACT },
            { "decorate", TokenKind::DECORATE },
            { "record", TokenKind::RECORD },
            { "assert", TokenKind::ASSERT },
            { "typeof", TokenKind::TYPEOF },
            { "typename", TokenKind::TYPENAME },
            { "defer", TokenKind::DEFER },
            { "meta", TokenKind::META },
            { "macro", TokenKind::MACRO },
            { "where", TokenKind::WHERE },
            { "countof", TokenKind::COUNTOF },
            { "requires", TokenKind::REQUIRES },
            { "shad", TokenKind::SHAD },
            { "uniform", TokenKind::UNIFORM },
        });
    } // namespace

    constexpr std::span<const std::pair<std::string_view, TokenKind>> TokenKindUtil::keywords = keywordTable;

    std::string_view TokenKindUtil::toString(TokenKind kind) noexcept {
        switch (kind) {
            matchTokenKind(TokenKind::IDENTIFIER);
            matchTokenKind(TokenKind::NUMBER);
            matchTokenKind(TokenKind::STRING);
            matchTokenKind(TokenKind::LET);
            matchTokenKind(TokenKind::CONST_KEYWORD);
            matchTokenKind(TokenKind::FUNC);
            matchTokenKind(TokenKind::RETURN);
            matchTokenKind(TokenKind::IF);
            matchTokenKind(TokenKind::ELSE);
            matchTokenKind(TokenKind::FOR);
            matchTokenKind(TokenKind::WHILE);
            matchTokenKind(TokenKind::LABEL);
            matchTokenKind(TokenKind::BREAK);
            matchTokenKind(TokenKind::CONTINUE);
            matchTokenKind(TokenKind::SWITCH);
            matchTokenKind(TokenKind::CASE);
            matchTokenKind(TokenKind::DEFAULT);
            matchTokenKind(TokenKind::WHEN);
            matchTokenKind(TokenKind::TRY);
            matchTokenKind(TokenKind::CALLEE);
            matchTokenKind(TokenKind::IN_KEYWORD);
            matchTokenKind(TokenKind::RELOAD);
            matchTokenKind(TokenKind::INIT);
            matchTokenKind(TokenKind::COMMAND);
            matchTokenKind(TokenKind::INT_TYPE);
            matchTokenKind(TokenKind::LONG_TYPE);
            matchTokenKind(TokenKind::FLOAT_TYPE);
            matchTokenKind(TokenKind::DOUBLE_TYPE);
            matchTokenKind(TokenKind::BOOL_TYPE);
            matchTokenKind(TokenKind::STRING_TYPE);
            matchTokenKind(TokenKind::LIST_TYPE);
            matchTokenKind(TokenKind::DICT_TYPE);
            matchTokenKind(TokenKind::CLASS);
            matchTokenKind(TokenKind::STRUCT);
            matchTokenKind(TokenKind::INTERFACE);
            matchTokenKind(TokenKind::TYPE);
            matchTokenKind(TokenKind::ENUM);
            matchTokenKind(TokenKind::OPAQUE);
            matchTokenKind(TokenKind::EXTENDS);
            matchTokenKind(TokenKind::IMPLEMENTS);
            matchTokenKind(TokenKind::THIS);
            matchTokenKind(TokenKind::SUPER);
            matchTokenKind(TokenKind::PRIVATE);
            matchTokenKind(TokenKind::PROTECTED);
            matchTokenKind(TokenKind::PUBLIC);
            matchTokenKind(TokenKind::STATIC);
            matchTokenKind(TokenKind::INSTANCEOF);
            matchTokenKind(TokenKind::FINAL);
            matchTokenKind(TokenKind::OVERRIDE);
            matchTokenKind(TokenKind::NONE);
            matchTokenKind(TokenKind::OP);
            matchTokenKind(TokenKind::VOID_KEYWORD);
            matchTokenKind(TokenKind::WEAK);
            matchTokenKind(TokenKind::TRUE_LITERAL);
            matchTokenKind(TokenKind::FALSE_LITERAL);
            matchTokenKind(TokenKind::IMPORT);
            matchTokenKind(TokenKind::AS);
            matchTokenKind(TokenKind::SELF);
            matchTokenKind(TokenKind::METADATA);
            matchTokenKind(TokenKind::EXPORT);
            matchTokenKind(TokenKind::ASYNC);
            matchTokenKind(TokenKind::AWAIT);
            matchTokenKind(TokenKind::YIELD);
            matchTokenKind(TokenKind::FROM);
            matchTokenKind(TokenKind::ABSTRACT);
            matchTokenKind(TokenKind::DECORATE);
            matchTokenKind(TokenKind::RECORD);
            matchTokenKind(TokenKind::ASSERT);
            matchTokenKind(TokenKind::TYPEOF);
            matchTokenKind(TokenKind::TYPENAME);
            matchTokenKind(TokenKind::DEFER);
            matchTokenKind(TokenKind::META);
            matchTokenKind(TokenKind::MACRO);
            matchTokenKind(TokenKind::WHERE);
            matchTokenKind(TokenKind::COUNTOF);
            matchTokenKind(TokenKind::REQUIRES);
            matchTokenKind(TokenKind::SHAD);
            matchTokenKind(TokenKind::UNIFORM);
            matchTokenKind(TokenKind::PLUS);
            matchTokenKind(TokenKind::MINUS);
            matchTokenKind(TokenKind::ASTERISK);
            matchTokenKind(TokenKind::SLASH);
            matchTokenKind(TokenKind::DOUBLE_SLASH);
            matchTokenKind(TokenKind::PERCENT);
            matchTokenKind(TokenKind::DOUBLE_ASTERISK);
            matchTokenKind(TokenKind::PLUS_EQUAL);
            matchTokenKind(TokenKind::MINUS_EQUAL);
            matchTokenKind(TokenKind::ASTERISK_EQUAL);
            matchTokenKind(TokenKind::SLASH_EQUAL);
            matchTokenKind(TokenKind::DOUBLE_SLASH_EQUAL);
            matchTokenKind(TokenKind::PERCENT_EQUAL);
            matchTokenKind(TokenKind::DOUBLE_ASTERISK_EQUAL);
            matchTokenKind(TokenKind::EQUAL);
            matchTokenKind(TokenKind::DOUBLE_QUESTION_EQUAL);
            matchTokenKind(TokenKind::DOUBLE_EQUAL);
            matchTokenKind(TokenKind::TRIPLE_EQUAL);
            matchTokenKind(TokenKind::EXCLAMATION_EQUAL);
            matchTokenKind(TokenKind::EXCLAMATION_DOUBLE_EQUAL);
            matchTokenKind(TokenKind::RIGHT_ANGLE);
            matchTokenKind(TokenKind::RIGHT_ANGLE_EQUAL);
            matchTokenKind(TokenKind::LEFT_ANGLE);
            matchTokenKind(TokenKind::LEFT_ANGLE_EQUAL);
            matchTokenKind(TokenKind::LEFT_ANGLE_EQUAL_RIGHT_ANGLE);
            matchTokenKind(TokenKind::DOUBLE_AMPERSAND);
            matchTokenKind(TokenKind::DOUBLE_PIPE);
            matchTokenKind(TokenKind::DOUBLE_QUESTION);
            matchTokenKind(TokenKind::EXCLAMATION);
            matchTokenKind(TokenKind::ARROW);
            matchTokenKind(TokenKind::AMPERSAND);
            matchTokenKind(TokenKind::PIPE);
            matchTokenKind(TokenKind::CARET);
            matchTokenKind(TokenKind::TILDE);
            matchTokenKind(TokenKind::DOUBLE_LEFT_ANGLE);
            matchTokenKind(TokenKind::DOUBLE_RIGHT_ANGLE);
            matchTokenKind(TokenKind::TRIPLE_RIGHT_ANGLE);
            matchTokenKind(TokenKind::AMPERSAND_EQUAL);
            matchTokenKind(TokenKind::PIPE_EQUAL);
            matchTokenKind(TokenKind::CARET_EQUAL);
            matchTokenKind(TokenKind::DOUBLE_LEFT_ANGLE_EQUAL);
            matchTokenKind(TokenKind::DOUBLE_RIGHT_ANGLE_EQUAL);
            matchTokenKind(TokenKind::TRIPLE_RIGHT_ANGLE_EQUAL);
            matchTokenKind(TokenKind::DOT);
            matchTokenKind(TokenKind::COMMA);
            matchTokenKind(TokenKind::COLON);
            matchTokenKind(TokenKind::QUESTION);
            matchTokenKind(TokenKind::QUESTION_DOT);
            matchTokenKind(TokenKind::DOUBLE_DOT);
            matchTokenKind(TokenKind::TRIPLE_DOT);
            matchTokenKind(TokenKind::LEFT_PARENTHESIS);
            matchTokenKind(TokenKind::RIGHT_PARENTHESIS);
            matchTokenKind(TokenKind::LEFT_BRACE);
            matchTokenKind(TokenKind::RIGHT_BRACE);
            matchTokenKind(TokenKind::LEFT_BRACKET);
            matchTokenKind(TokenKind::RIGHT_BRACKET);
            matchTokenKind(TokenKind::SELECTOR_PREFIX);
            matchTokenKind(TokenKind::INTERPOLATION_START);
            matchTokenKind(TokenKind::VANILLA_COMMAND);
            matchTokenKind(TokenKind::LEXICAL_ERROR);
            matchTokenKind(TokenKind::END_OF_FILE);
            default:
                return "Unknown vnlc::TokenKind";
        }
    }

    bool TokenKindUtil::isKeyword(TokenKind kind) noexcept {
        for (auto& [keyword, keywordKind] : keywords) {
            if (kind == keywordKind) {
                return true;
            }
        }

        return false;
    }

    bool TokenKindUtil::isGeneralizedIdentifier(TokenKind kind) noexcept {
        return isKeyword(kind) || kind == TokenKind::IDENTIFIER;
    }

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

#undef matchTokenKind