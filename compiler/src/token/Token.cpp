#include "Token.hpp"
#include <array>
#include <span>
#include <string_view>
#include <utility>

#define VNLC_MATCH_TOKEN_KIND(kind) \
    case kind:                      \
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
            { "void", TokenKind::VOID_TYPE },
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
            { "weak", TokenKind::WEAK },
            { "true", TokenKind::TRUE_LITERAL },
            { "false", TokenKind::FALSE_LITERAL },
            { "import", TokenKind::IMPORT },
            { "as", TokenKind::AS },
            { "self", TokenKind::SELF },
            { "package", TokenKind::PACKAGE },
            { "metadata", TokenKind::METADATA },
            { "version", TokenKind::VERSION },
            { "namespace", TokenKind::NAMESPACE },
            { "out", TokenKind::OUT_KEYWORD },
            { "generic", TokenKind::GENERIC },
            { "async", TokenKind::ASYNC },
            { "await", TokenKind::AWAIT },
            { "yield", TokenKind::YIELD },
            { "from", TokenKind::FROM },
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
            { "sats", TokenKind::SATS },
            { "is", TokenKind::IS },
            { "shad", TokenKind::SHAD },
            { "uniform", TokenKind::UNIFORM },
            { "comp", TokenKind::COMP },
        });
    } // namespace

    constexpr std::span<const std::pair<std::string_view, TokenKind>> TokenKindUtil::keywords = keywordTable;

    std::string_view TokenKindUtil::toString(TokenKind kind) noexcept {
        switch (kind) {
            VNLC_MATCH_TOKEN_KIND(TokenKind::IDENTIFIER);
            VNLC_MATCH_TOKEN_KIND(TokenKind::NUMBER);
            VNLC_MATCH_TOKEN_KIND(TokenKind::STRING);
            VNLC_MATCH_TOKEN_KIND(TokenKind::LET);
            VNLC_MATCH_TOKEN_KIND(TokenKind::CONST_KEYWORD);
            VNLC_MATCH_TOKEN_KIND(TokenKind::FUNC);
            VNLC_MATCH_TOKEN_KIND(TokenKind::RETURN);
            VNLC_MATCH_TOKEN_KIND(TokenKind::IF);
            VNLC_MATCH_TOKEN_KIND(TokenKind::ELSE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::FOR);
            VNLC_MATCH_TOKEN_KIND(TokenKind::WHILE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::LABEL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::BREAK);
            VNLC_MATCH_TOKEN_KIND(TokenKind::CONTINUE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::SWITCH);
            VNLC_MATCH_TOKEN_KIND(TokenKind::CASE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DEFAULT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::WHEN);
            VNLC_MATCH_TOKEN_KIND(TokenKind::TRY);
            VNLC_MATCH_TOKEN_KIND(TokenKind::CALLEE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::IN_KEYWORD);
            VNLC_MATCH_TOKEN_KIND(TokenKind::RELOAD);
            VNLC_MATCH_TOKEN_KIND(TokenKind::INIT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::COMMAND);
            VNLC_MATCH_TOKEN_KIND(TokenKind::INT_TYPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::LONG_TYPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::FLOAT_TYPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_TYPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::BOOL_TYPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::STRING_TYPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::LIST_TYPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DICT_TYPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::VOID_TYPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::CLASS);
            VNLC_MATCH_TOKEN_KIND(TokenKind::STRUCT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::INTERFACE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::TYPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::ENUM);
            VNLC_MATCH_TOKEN_KIND(TokenKind::OPAQUE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::EXTENDS);
            VNLC_MATCH_TOKEN_KIND(TokenKind::IMPLEMENTS);
            VNLC_MATCH_TOKEN_KIND(TokenKind::THIS);
            VNLC_MATCH_TOKEN_KIND(TokenKind::SUPER);
            VNLC_MATCH_TOKEN_KIND(TokenKind::PRIVATE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::PROTECTED);
            VNLC_MATCH_TOKEN_KIND(TokenKind::PUBLIC);
            VNLC_MATCH_TOKEN_KIND(TokenKind::STATIC);
            VNLC_MATCH_TOKEN_KIND(TokenKind::INSTANCEOF);
            VNLC_MATCH_TOKEN_KIND(TokenKind::FINAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::OVERRIDE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::NONE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::OP);
            VNLC_MATCH_TOKEN_KIND(TokenKind::WEAK);
            VNLC_MATCH_TOKEN_KIND(TokenKind::TRUE_LITERAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::FALSE_LITERAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::IMPORT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::AS);
            VNLC_MATCH_TOKEN_KIND(TokenKind::SELF);
            VNLC_MATCH_TOKEN_KIND(TokenKind::PACKAGE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::METADATA);
            VNLC_MATCH_TOKEN_KIND(TokenKind::VERSION);
            VNLC_MATCH_TOKEN_KIND(TokenKind::NAMESPACE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::OUT_KEYWORD);
            VNLC_MATCH_TOKEN_KIND(TokenKind::GENERIC);
            VNLC_MATCH_TOKEN_KIND(TokenKind::ASYNC);
            VNLC_MATCH_TOKEN_KIND(TokenKind::AWAIT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::YIELD);
            VNLC_MATCH_TOKEN_KIND(TokenKind::FROM);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DECORATE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::RECORD);
            VNLC_MATCH_TOKEN_KIND(TokenKind::ASSERT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::TYPEOF);
            VNLC_MATCH_TOKEN_KIND(TokenKind::TYPENAME);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DEFER);
            VNLC_MATCH_TOKEN_KIND(TokenKind::META);
            VNLC_MATCH_TOKEN_KIND(TokenKind::MACRO);
            VNLC_MATCH_TOKEN_KIND(TokenKind::WHERE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::COUNTOF);
            VNLC_MATCH_TOKEN_KIND(TokenKind::REQUIRES);
            VNLC_MATCH_TOKEN_KIND(TokenKind::SATS);
            VNLC_MATCH_TOKEN_KIND(TokenKind::IS);
            VNLC_MATCH_TOKEN_KIND(TokenKind::SHAD);
            VNLC_MATCH_TOKEN_KIND(TokenKind::UNIFORM);
            VNLC_MATCH_TOKEN_KIND(TokenKind::COMP);
            VNLC_MATCH_TOKEN_KIND(TokenKind::PLUS);
            VNLC_MATCH_TOKEN_KIND(TokenKind::MINUS);
            VNLC_MATCH_TOKEN_KIND(TokenKind::ASTERISK);
            VNLC_MATCH_TOKEN_KIND(TokenKind::SLASH);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_SLASH);
            VNLC_MATCH_TOKEN_KIND(TokenKind::PERCENT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_ASTERISK);
            VNLC_MATCH_TOKEN_KIND(TokenKind::PLUS_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::MINUS_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::ASTERISK_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::SLASH_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_SLASH_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::PERCENT_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_ASTERISK_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_QUESTION_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::TRIPLE_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::EXCLAMATION_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::EXCLAMATION_DOUBLE_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::RIGHT_ANGLE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::RIGHT_ANGLE_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::LEFT_ANGLE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::LEFT_ANGLE_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::LEFT_ANGLE_EQUAL_RIGHT_ANGLE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_AMPERSAND);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_PIPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_QUESTION);
            VNLC_MATCH_TOKEN_KIND(TokenKind::EXCLAMATION);
            VNLC_MATCH_TOKEN_KIND(TokenKind::ARROW);
            VNLC_MATCH_TOKEN_KIND(TokenKind::AMPERSAND);
            VNLC_MATCH_TOKEN_KIND(TokenKind::PIPE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::CARET);
            VNLC_MATCH_TOKEN_KIND(TokenKind::TILDE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_LEFT_ANGLE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_RIGHT_ANGLE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::TRIPLE_RIGHT_ANGLE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::AMPERSAND_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::PIPE_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::CARET_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_LEFT_ANGLE_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_RIGHT_ANGLE_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::TRIPLE_RIGHT_ANGLE_EQUAL);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::COMMA);
            VNLC_MATCH_TOKEN_KIND(TokenKind::COLON);
            VNLC_MATCH_TOKEN_KIND(TokenKind::QUESTION);
            VNLC_MATCH_TOKEN_KIND(TokenKind::QUESTION_DOT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::DOUBLE_DOT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::TRIPLE_DOT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::LEFT_PARENTHESIS);
            VNLC_MATCH_TOKEN_KIND(TokenKind::RIGHT_PARENTHESIS);
            VNLC_MATCH_TOKEN_KIND(TokenKind::LEFT_BRACE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::RIGHT_BRACE);
            VNLC_MATCH_TOKEN_KIND(TokenKind::LEFT_BRACKET);
            VNLC_MATCH_TOKEN_KIND(TokenKind::RIGHT_BRACKET);
            VNLC_MATCH_TOKEN_KIND(TokenKind::SELECTOR_PREFIX);
            VNLC_MATCH_TOKEN_KIND(TokenKind::INTERPOLATION_START);
            VNLC_MATCH_TOKEN_KIND(TokenKind::VANILLA_COMMAND);
            VNLC_MATCH_TOKEN_KIND(TokenKind::VANILLA_MACRO_ARGUMENT);
            VNLC_MATCH_TOKEN_KIND(TokenKind::EXPANDED_PLACEHOLDER);
            VNLC_MATCH_TOKEN_KIND(TokenKind::COMMAND_END);
            VNLC_MATCH_TOKEN_KIND(TokenKind::LEXICAL_ERROR);
            VNLC_MATCH_TOKEN_KIND(TokenKind::END_OF_FILE);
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