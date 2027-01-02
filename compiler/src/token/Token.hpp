#pragma once

#include "common/SourceLocation.hpp"
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace vnlc {
    enum class TokenKind : std::uint8_t {
        IDENTIFIER,
        NUMBER,
        STRING,
        LET,
        CONST_KEYWORD,
        FUNC,
        RETURN,
        IF,
        UNLESS,
        ELSE,
        FOR,
        WHILE,
        DO,
        LABEL,
        BREAK,
        CONTINUE,
        SWITCH,
        CASE,
        DEFAULT,
        WHEN,
        TRY,
        CALLEE,
        IN_KEYWORD,
        RELOAD,
        INIT,
        COMMAND,
        INT_TYPE,
        LONG_TYPE,
        FLOAT_TYPE,
        DOUBLE_TYPE,
        BOOL_TYPE,
        STRING_TYPE,
        LIST_TYPE,
        DICT_TYPE,
        VOID_TYPE,
        CLASS,
        STRUCT,
        INTERFACE,
        TYPE,
        ENUM,
        OPAQUE,
        EXTENDS,
        IMPLEMENTS,
        THIS,
        SUPER,
        PRIVATE,
        PROTECTED,
        PUBLIC,
        STATIC,
        INSTANCEOF,
        FINAL,
        OVERRIDE,
        NONE,
        OP,
        WEAK,
        TRUE_LITERAL,
        FALSE_LITERAL,
        IMPORT,
        AS,
        SELF,
        PACKAGE,
        METADATA,
        VERSION,
        NAMESPACE,
        OUT_KEYWORD,
        GENERIC,
        ASYNC,
        AWAIT,
        YIELD,
        FROM,
        DECORATE,
        RECORD,
        ASSERT,
        TYPEOF,
        TYPENAME,
        DEFER,
        META,
        MACRO,
        WHERE,
        COUNTOF,
        REQUIRES,
        SATS,
        IS,
        SHAD,
        UNIFORM,
        COMP,
        METAINFO,
        RUNTIMEINFO,
        PLUS,                         // +
        MINUS,                        // -
        ASTERISK,                     // *
        SLASH,                        // /
        DOUBLE_SLASH,                 // //
        PERCENT,                      // %
        DOUBLE_ASTERISK,              // **
        PLUS_EQUAL,                   // +=
        MINUS_EQUAL,                  // -=
        ASTERISK_EQUAL,               // *=
        SLASH_EQUAL,                  // /=
        DOUBLE_SLASH_EQUAL,           // //=
        PERCENT_EQUAL,                // %=
        DOUBLE_ASTERISK_EQUAL,        // **=
        EQUAL,                        // =
        DOUBLE_QUESTION_EQUAL,        // ??=
        DOUBLE_EQUAL,                 // ==
        TRIPLE_EQUAL,                 // ===
        EXCLAMATION_EQUAL,            // !=
        EXCLAMATION_DOUBLE_EQUAL,     // !==
        RIGHT_ANGLE,                  // >
        RIGHT_ANGLE_EQUAL,            // >=
        LEFT_ANGLE,                   // <
        LEFT_ANGLE_EQUAL,             // <=
        LEFT_ANGLE_EQUAL_RIGHT_ANGLE, // <=>
        DOUBLE_AMPERSAND,             // &&
        DOUBLE_PIPE,                  // ||
        DOUBLE_QUESTION,              // ??
        EXCLAMATION,                  // !
        ARROW,                        // ->
        AMPERSAND,                    // &
        PIPE,                         // |
        CARET,                        // ^
        TILDE,                        // ~
        DOUBLE_LEFT_ANGLE,            // <<
        DOUBLE_RIGHT_ANGLE,           // >>
        TRIPLE_RIGHT_ANGLE,           // >>>
        AMPERSAND_EQUAL,              // &=
        PIPE_EQUAL,                   // |=
        CARET_EQUAL,                  // ^=
        DOUBLE_LEFT_ANGLE_EQUAL,      // <<=
        DOUBLE_RIGHT_ANGLE_EQUAL,     // >>=
        TRIPLE_RIGHT_ANGLE_EQUAL,     // >>>=
        DOT,                          // .
        COMMA,                        // ,
        COLON,                        // :
        QUESTION,                     // ?
        QUESTION_DOT,                 // ?.
        DOUBLE_DOT,                   // ..
        TRIPLE_DOT,                   // ...
        LEFT_PARENTHESIS,             // (
        RIGHT_PARENTHESIS,            // )
        LEFT_BRACE,                   // {
        RIGHT_BRACE,                  // }
        LEFT_BRACKET,                 // [
        RIGHT_BRACKET,                // ]
        SELECTOR_PREFIX,              // @p, @r, @a, @e, @s, @n
        INTERPOLATION_START,          // $(
        VANILLA_COMMAND,
        VANILLA_MACRO_ARGUMENT, // $(...)
        EXPANDED_PLACEHOLDER,   // %(...)
        COMMAND_END,
        LEXICAL_ERROR,
        END_OF_FILE,
    };

    namespace TokenKindUtil {
        extern const std::span<const std::pair<std::string_view, TokenKind>> keywords;

        [[nodiscard]] constexpr std::string_view toString(TokenKind kind) noexcept;
        [[nodiscard]] constexpr bool isKeyword(TokenKind kind) noexcept;
        [[nodiscard]] constexpr bool isGeneralizedIdentifier(TokenKind kind) noexcept;
    } // namespace TokenKindUtil

    class ModuleLexer;

    class Token {
    private:
        TokenKind kind;
        std::string value;
        SourceLocation location;
        bool endsWithNewlineOrEof = false;
        std::vector<std::string_view> prevComments; // empty if no comment before this token

        void setEndsWithNewlineOrEof(bool endsWithNewlineOrEof) noexcept;
        void setPrevComments(std::vector<std::string_view>&& prevComments) noexcept;

        friend class ModuleLexer;

    public:
        Token(TokenKind kind, std::string_view value, const SourceLocation& location);

        Token(const Token& other) = delete;
        Token(Token&& other) noexcept = default;

        Token& operator=(const Token& other) = delete;
        Token& operator=(Token&& other) noexcept = default;

        [[nodiscard]] TokenKind getKind() const noexcept;
        [[nodiscard]] const SourceLocation& locate() const noexcept;
        [[nodiscard]] std::string_view getValue() const noexcept;
        [[nodiscard]] bool doesEndWithNewlineOrEof() const noexcept;
        [[nodiscard]] const std::vector<std::string_view>& getPrevComments() const noexcept;
    };
} // namespace vnlc

#include "Token.ipp"