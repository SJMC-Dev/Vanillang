#include "Lexer.hpp"
#include "token/Token.hpp"
#include <algorithm>
#include <array>
#include <string>
#include <string_view>
#include <unordered_map>

namespace vnlc {
    LexerResult::LexerResult(std::vector<Token>&& tokens) : tokens(std::move(tokens)) {}

    const std::vector<Token>& LexerResult::getTokens() const noexcept {
        return tokens;
    }

    Lexer::Lexer(std::string_view code) : code(code) {}

    char Lexer::peek(std::size_t index) const noexcept {
        std::size_t target = currentOffset + index;
        if (target < code.size()) {
            return code[target];
        }

        return static_cast<char>(std::char_traits<char>::eof());
    }

    bool Lexer::blank(std::size_t index) const noexcept {
        char ch = peek(index);
        return ch == ' ' || ch == '\t' || ch == '\r';
    }

    bool Lexer::number(std::size_t index) const noexcept {
        char ch = peek(index);
        return ch >= '0' && ch <= '9';
    }

    bool Lexer::special(std::size_t index) const noexcept {
        static constexpr std::string_view specialChars = "+-*/=!<>|&^%~?:.,;(){}[]#@$\\`\"'";

        char ch = peek(index);
        return specialChars.find(ch) != std::string_view::npos;
    }

    bool Lexer::newline(std::size_t index) const noexcept {
        return peek(index) == '\n';
    }

    bool Lexer::eof(std::size_t index) const noexcept {
        return peek(index) == static_cast<char>(std::char_traits<char>::eof());
    }

    bool Lexer::separator(std::size_t index) const noexcept {
        return eof(index) || blank(index) || special(index) || newline(index);
    }

    void Lexer::advance() {
        if (eof()) {
            exhausted = true;
            return;
        }

        if (newline()) {
            currentLine++;
            currentColumn = 0;
        }

        const auto utf8CharLen = [](unsigned char c) {
            if (c < 0x80) return 1;           // 0xxxxxxx  ASCII
            if ((c & 0xE0) == 0xC0) return 2; // 110xxxxx
            if ((c & 0xF0) == 0xE0) return 3; // 1110xxxx
            if ((c & 0xF8) == 0xF0) return 4; // 11110xxx
            return 1;
        };

        std::size_t len = utf8CharLen(peek());
        if (currentOffset + len > code.size()) len = 1;
        for (std::size_t i = 1; i < len; i++) {
            if ((static_cast<unsigned char>(peek(i)) & 0xC0) != 0x80) {
                len = 1;
                break;
            }
        }

        currentOffset += len;
        currentColumn++;
    }

    std::string_view Lexer::value() const noexcept {
        return code.substr(lastOffset, currentOffset - lastOffset);
    }

    bool Lexer::hasNext() const noexcept {
        return !exhausted;
    }

    Token Lexer::scanTokenStartsWithNumber() {
        enum class Base : std::uint8_t {
            DEC,
            BIN,
            OCT,
            HEX,
        };

        static const std::unordered_map<char, Base> baseFlags{
            { 'b', Base::BIN }, { 'B', Base::BIN }, { 'o', Base::OCT }, { 'O', Base::OCT }, { 'x', Base::HEX }, { 'X', Base::HEX },
        };

        bool existE = false;
        bool existDot = mode == LexerMode::NUMBER_STARTS_WITH_DOT;
        bool nonDecimal = false;
        Base base = Base::DEC;

        mode = LexerMode::DEFAULT;

        std::string_view hexDigits = "0123456789abcdefABCDEF";
        std::string_view octalDigits = "01234567";
        std::string_view binaryDigits = "01";
        std::string_view nonDecimalFlags = "xobXOB";
        std::string_view exponentFlags = "eE";
        std::string_view integerSuffixes = "iIlL";
        std::string_view floatSuffixes = "fFdD";

        const auto lexicalError = [&]() -> Token {
            while (!separator()) {
                advance();
            }

            return {
                TokenKind::LEXICAL_ERROR,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        };

        const auto digit = [&]() {
            switch (base) {
                case Base::BIN:
                    return binaryDigits.find(peek()) != std::string_view::npos;
                case Base::OCT:
                    return octalDigits.find(peek()) != std::string_view::npos;
                case Base::HEX:
                    return hexDigits.find(peek()) != std::string_view::npos;
                case Base::DEC:
                    return number();
            }

            return false;
        };

        while (true) {
            if (peek() != '.' && separator()) {
                break;
            }

            if (currentOffset == lastOffset && peek() == '0' && nonDecimalFlags.find(peek(1)) != std::string_view::npos) {
                nonDecimal = true;
                advance();
                base = baseFlags.at(peek());
                advance();

                if (!digit()) {
                    return lexicalError();
                }

                continue;
            }

            if (peek() == '.') {
                if (peek(1) == '.') {
                    break;
                }

                advance();

                if (nonDecimal || existE || existDot) {
                    return lexicalError();
                }

                existDot = true;
                continue;
            }

            if (!nonDecimal && exponentFlags.find(peek()) != std::string_view::npos) {
                advance();

                if (existE) {
                    return lexicalError();
                }

                if (peek() == '+' || peek() == '-') {
                    advance();
                }

                if (!number()) {
                    return lexicalError();
                }

                advance();
                existE = true;
                continue;
            }

            if (!digit()) {
                if (existDot || existE) {
                    if (floatSuffixes.find(peek()) == std::string_view::npos) {
                        return lexicalError();
                    }
                } else {
                    if (integerSuffixes.find(peek()) == std::string_view::npos) {
                        return lexicalError();
                    }
                }

                advance();

                if (!separator()) {
                    return lexicalError();
                }

                break;
            }

            advance();
        }

        return {
            TokenKind::NUMBER,
            value(),
            {
                .line = lastLine,
                .column = lastColumn,
                .offset = lastOffset,
                .length = value().size(),
            },
        };
    }

    Token Lexer::scanTokenStartsWithSpecial() {
        if (peek() == '+') {
            advance();

            if (peek() == '=') {
                advance();
                return {
                    TokenKind::PLUS_EQUAL,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else {
                return {
                    TokenKind::PLUS,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '-') {
            advance();

            if (peek() == '=') {
                advance();
                return {
                    TokenKind::MINUS_EQUAL,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else if (peek() == '>') {
                advance();
                return {
                    TokenKind::ARROW,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else {
                return {
                    TokenKind::MINUS,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '*') {
            advance();

            if (peek() == '=') {
                advance();
                return {
                    TokenKind::ASTERISK_EQUAL,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else if (peek() == '*') {
                advance();

                if (peek() == '=') {
                    advance();
                    return {
                        TokenKind::DOUBLE_ASTERISK_EQUAL,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                } else {
                    return {
                        TokenKind::DOUBLE_ASTERISK,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }
            } else {
                return {
                    TokenKind::ASTERISK,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '/') {
            advance();

            if (peek() == '=') {
                advance();
                return {
                    TokenKind::SLASH_EQUAL,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else if (peek() == '/') {
                advance();

                if (peek() == '=') {
                    advance();
                    return {
                        TokenKind::DOUBLE_SLASH_EQUAL,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                } else {
                    return {
                        TokenKind::DOUBLE_SLASH,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }
            } else {
                return {
                    TokenKind::SLASH,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '%') {
            advance();

            if (peek() == '=') {
                advance();
                return {
                    TokenKind::PERCENT_EQUAL,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else {
                return {
                    TokenKind::PERCENT,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '<') {
            advance();

            if (peek() == '=') {
                advance();

                if (peek() == '>') {
                    advance();
                    return {
                        TokenKind::LEFT_ANGLE_EQUAL_RIGHT_ANGLE,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                } else {
                    return {
                        TokenKind::LEFT_ANGLE_EQUAL,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }
            } else if (peek() == '<') {
                advance();

                if (peek() == '=') {
                    advance();
                    return {
                        TokenKind::DOUBLE_LEFT_ANGLE_EQUAL,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                } else {
                    return {
                        TokenKind::DOUBLE_LEFT_ANGLE,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }
            } else {
                return {
                    TokenKind::LEFT_ANGLE,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '>') {
            advance();

            if (peek() == '=') {
                advance();
                return {
                    TokenKind::RIGHT_ANGLE_EQUAL,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else if (peek() == '>') {
                advance();

                if (peek() == '=') {
                    advance();
                    return {
                        TokenKind::DOUBLE_RIGHT_ANGLE_EQUAL,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                } else if (peek() == '>') {
                    advance();

                    if (peek() == '=') {
                        advance();
                        return {
                            TokenKind::TRIPLE_RIGHT_ANGLE_EQUAL,
                            value(),
                            {
                                .line = lastLine,
                                .column = lastColumn,
                                .offset = lastOffset,
                                .length = value().size(),
                            },
                        };
                    } else {
                        return {
                            TokenKind::TRIPLE_RIGHT_ANGLE,
                            value(),
                            {
                                .line = lastLine,
                                .column = lastColumn,
                                .offset = lastOffset,
                                .length = value().size(),
                            },
                        };
                    }
                } else {
                    return {
                        TokenKind::DOUBLE_RIGHT_ANGLE,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }
            } else {
                return {
                    TokenKind::RIGHT_ANGLE,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '=') {
            advance();

            if (peek() == '=') {
                advance();

                if (peek() == '=') {
                    advance();
                    return {
                        TokenKind::TRIPLE_EQUAL,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                } else {
                    return {
                        TokenKind::DOUBLE_EQUAL,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }
            } else {
                return {
                    TokenKind::EQUAL,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '?') {
            advance();

            if (peek() == '?') {
                advance();

                if (peek() == '=') {
                    advance();
                    return {
                        TokenKind::DOUBLE_QUESTION_EQUAL,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                } else {
                    return {
                        TokenKind::DOUBLE_QUESTION,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }
            } else if (peek() == '.' && !number(1)) {
                advance();
                return {
                    TokenKind::QUESTION_DOT,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else {
                return {
                    TokenKind::QUESTION,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '!') {
            advance();

            if (peek() == '=') {
                advance();

                if (peek() == '=') {
                    advance();
                    return {
                        TokenKind::EXCLAMATION_DOUBLE_EQUAL,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                } else {
                    return {
                        TokenKind::EXCLAMATION_EQUAL,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }
            } else {
                return {
                    TokenKind::EXCLAMATION,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '&') {
            advance();

            if (peek() == '&') {
                advance();
                return {
                    TokenKind::DOUBLE_AMPERSAND,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else if (peek() == '=') {
                advance();
                return {
                    TokenKind::AMPERSAND_EQUAL,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else {
                return {
                    TokenKind::AMPERSAND,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '|') {
            advance();

            if (peek() == '|') {
                advance();
                return {
                    TokenKind::DOUBLE_PIPE,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else if (peek() == '=') {
                advance();
                return {
                    TokenKind::PIPE_EQUAL,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else {
                return {
                    TokenKind::PIPE,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '^') {
            advance();

            if (peek() == '=') {
                advance();
                return {
                    TokenKind::CARET_EQUAL,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else {
                return {
                    TokenKind::CARET,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '~') {
            advance();
            return {
                TokenKind::TILDE,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        } else if (peek() == '.') {
            advance();

            if (peek() == '.') {
                advance();

                if (peek() == '.') {
                    advance();
                    return {
                        TokenKind::TRIPLE_DOT,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                } else {
                    return {
                        TokenKind::DOUBLE_DOT,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }
            } else if (number()) {
                mode = LexerMode::NUMBER_STARTS_WITH_DOT;
                return scanTokenStartsWithNumber();
            } else {
                return {
                    TokenKind::DOT,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == ',') {
            advance();
            return {
                TokenKind::COMMA,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        } else if (peek() == ':') {
            advance();
            return {
                TokenKind::COLON,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        } else if (peek() == '(') {
            advance();

            if (parenthesisCounter >= 0) {
                parenthesisCounter++;
            }

            return {
                TokenKind::LEFT_PARENTHESIS,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        } else if (peek() == ')') {
            advance();

            if (parenthesisCounter > 0) {
                parenthesisCounter--;
                if (parenthesisCounter == 0) {
                    parenthesisCounter = parenthesisCounterStack.top();
                    parenthesisCounterStack.pop();

                    mode = formatStringModeStack.top();
                    formatStringModeStack.pop();
                }
            }

            return {
                TokenKind::RIGHT_PARENTHESIS,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        } else if (peek() == '{') {
            advance();
            return {
                TokenKind::LEFT_BRACE,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        } else if (peek() == '}') {
            advance();
            return {
                TokenKind::RIGHT_BRACE,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        } else if (peek() == '[') {
            advance();
            return {
                TokenKind::LEFT_BRACKET,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        } else if (peek() == ']') {
            advance();
            return {
                TokenKind::RIGHT_BRACKET,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        } else if (peek() == '#') {
            advance();

            if (peek() == '*') {
                advance();

                while (true) {
                    if (eof()) {
                        return {
                            TokenKind::LEXICAL_ERROR,
                            value(),
                            {
                                .line = lastLine,
                                .column = lastColumn,
                                .offset = lastOffset,
                                .length = value().size(),
                            },
                        };
                    }

                    if (peek() == '*' && peek(1) == '#') {
                        advance();
                        advance();
                        break;
                    }

                    advance();
                }

                return {
                    TokenKind::MULTI_LINE_COMMENT,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else {
                while (!eof() && !newline() && peek() != '\r') {
                    advance();
                }

                return {
                    TokenKind::SINGLE_LINE_COMMENT,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '@') {
            advance();

            std::string_view selectorPrefixes = "praesn";

            if (selectorPrefixes.find(peek()) != std::string_view::npos) {
                advance();

                if (!separator()) {
                    while (!separator()) {
                        advance();
                    }

                    return {
                        TokenKind::LEXICAL_ERROR,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }

                return {
                    TokenKind::SELECTOR_PREFIX,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else {
                while (!separator()) {
                    advance();
                }

                return {
                    TokenKind::LEXICAL_ERROR,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '$') {
            advance();

            if (mode == LexerMode::INTERPOLATION_START) {
                advance();

                parenthesisCounterStack.push(parenthesisCounter);
                parenthesisCounter = 1;
                mode = LexerMode::DEFAULT;

                return {
                    TokenKind::INTERPOLATION_START,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            } else {
                while (!separator()) {
                    advance();
                }

                return {
                    TokenKind::LEXICAL_ERROR,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }
        } else if (peek() == '"' || peek() == '\'') {
            mode = peek() == '"' ? LexerMode::DOUBLE_QUOTE_STRING : LexerMode::SINGLE_QUOTE_STRING;
            advance();
            return scanStringLiteral();
        } else {
            advance();

            while (!separator()) {
                advance();
            }

            return {
                TokenKind::LEXICAL_ERROR,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        }
    }

    Token Lexer::scanTokenStartsWithNewline() {
        static constexpr std::array<TokenKind, 5> commandExpectedTokens = {
            TokenKind::LEFT_BRACE, TokenKind::RIGHT_PARENTHESIS, TokenKind::STRING, TokenKind::LEFT_PARENTHESIS, TokenKind::COMMAND,
        };

        std::vector<TokenKind> actualTokens;
        for (auto it = tokens.rbegin(); it != tokens.rend() && actualTokens.size() < commandExpectedTokens.size(); it++) {
            if (it->getKind() == TokenKind::SINGLE_LINE_COMMENT || it->getKind() == TokenKind::MULTI_LINE_COMMENT) continue;
            if (it->getKind() == TokenKind::NEWLINE) continue;
            actualTokens.emplace_back(it->getKind());
        }
        if (actualTokens.size() == commandExpectedTokens.size()) {
            bool isCommandBegin = std::ranges::equal(actualTokens, commandExpectedTokens);
            if (isCommandBegin) mode = LexerMode::VANILLA_COMMAND;
        }

        advance();
        return {
            TokenKind::NEWLINE,
            value(),
            {
                .line = lastLine,
                .column = lastColumn,
                .offset = lastOffset,
                .length = value().size(),
            },
        };
    }

    Token Lexer::scanTokenStartsWithEof() {
        advance();
        return {
            TokenKind::END_OF_FILE,
            "",
            {
                .line = lastLine,
                .column = lastColumn,
                .offset = lastOffset,
                .length = 0,
            },
        };
    }

    Token Lexer::scanTokenStartsWithIdentifier() {
        bool error = false;

        if ((peek() == 'f' || peek() == 'F') && (peek(1) == '"' || peek(1) == '\'')) {
            mode = peek(1) == '"' ? LexerMode::DOUBLE_QUOTE_FORMAT_STRING : LexerMode::SINGLE_QUOTE_FORMAT_STRING;
            advance();
            advance();
            return scanFormatStringLiteral();
        }

        if ((peek() == 'r' || peek() == 'R') && (peek(1) == '"' || peek(1) == '\'')) {
            mode = peek(1) == '"' ? LexerMode::DOUBLE_QUOTE_RAW_STRING : LexerMode::SINGLE_QUOTE_RAW_STRING;
            advance();
            advance();
            return scanRawStringLiteral();
        }

        while (!eof() && !blank() && !special() && !newline()) {
            char ch = peek();

            bool isNumber = (ch >= '0' && ch <= '9');
            bool isUpperCase = (ch >= 'A' && ch <= 'Z');
            bool isLowerCase = (ch >= 'a' && ch <= 'z');
            bool isUnderline = (ch == '_');

            if (!(isNumber || isUpperCase || isLowerCase || isUnderline)) {
                advance();
                error = true;
                break;
            }

            advance();
        }

        if (error) {
            while (!separator()) {
                advance();
            }

            return {
                TokenKind::LEXICAL_ERROR,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        } else if (auto keyword = TokenKindUtil::keywords.find(value()); keyword != TokenKindUtil::keywords.end()) {
            return {
                keyword->second,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        } else {
            return {
                TokenKind::IDENTIFIER,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        }
    }

    Token Lexer::scanStringLiteral() {
        bool error = false;
        std::string_view escapeChars = "bfnrst\\\"'";

        while (true) {
            if (eof() || newline()) {
                mode = LexerMode::DEFAULT;
                return {
                    TokenKind::LEXICAL_ERROR,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }

            if (peek() == '\\') {
                advance();

                if (eof()) {
                    mode = LexerMode::DEFAULT;
                    return {
                        TokenKind::LEXICAL_ERROR,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }

                if (escapeChars.find(peek()) == std::string_view::npos) {
                    error = true;
                }

                advance();
                continue;
            }

            if ((mode == LexerMode::SINGLE_QUOTE_STRING && peek() == '\'') || (mode == LexerMode::DOUBLE_QUOTE_STRING && peek() == '"')) {
                advance();
                break;
            }

            advance();
        }

        mode = LexerMode::DEFAULT;

        if (error) {
            return {
                TokenKind::LEXICAL_ERROR,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        }

        return {
            TokenKind::STRING,
            value(),
            {
                .line = lastLine,
                .column = lastColumn,
                .offset = lastOffset,
                .length = value().size(),
            },
        };
    }

    Token Lexer::scanFormatStringLiteral() {
        bool error = false;
        std::string_view escapeChars = "bfnrst\\\"'$";

        while (true) {
            if (eof() || newline()) {
                mode = LexerMode::DEFAULT;
                return {
                    TokenKind::LEXICAL_ERROR,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }

            if (peek() == '\\') {
                advance();

                if (eof()) {
                    mode = LexerMode::DEFAULT;
                    return {
                        TokenKind::LEXICAL_ERROR,
                        value(),
                        {
                            .line = lastLine,
                            .column = lastColumn,
                            .offset = lastOffset,
                            .length = value().size(),
                        },
                    };
                }

                if (escapeChars.find(peek()) == std::string_view::npos) {
                    error = true;
                }

                advance();
                continue;
            }

            if ((mode == LexerMode::SINGLE_QUOTE_FORMAT_STRING && peek() == '\'') || (mode == LexerMode::DOUBLE_QUOTE_FORMAT_STRING && peek() == '"')) {
                advance();
                mode = LexerMode::DEFAULT;
                break;
            }

            if (peek() == '$' && peek(1) == '(') {
                formatStringModeStack.push(mode);
                mode = LexerMode::INTERPOLATION_START;
                break;
            }

            advance();
        }

        if (error) {
            return {
                TokenKind::LEXICAL_ERROR,
                value(),
                {
                    .line = lastLine,
                    .column = lastColumn,
                    .offset = lastOffset,
                    .length = value().size(),
                },
            };
        }

        return {
            TokenKind::STRING,
            value(),
            {
                .line = lastLine,
                .column = lastColumn,
                .offset = lastOffset,
                .length = value().size(),
            },
        };
    }

    Token Lexer::scanRawStringLiteral() {
        while (true) {
            if (eof() || newline()) {
                mode = LexerMode::DEFAULT;
                return {
                    TokenKind::LEXICAL_ERROR,
                    value(),
                    {
                        .line = lastLine,
                        .column = lastColumn,
                        .offset = lastOffset,
                        .length = value().size(),
                    },
                };
            }

            if ((mode == LexerMode::SINGLE_QUOTE_RAW_STRING && peek() == '\'') || (mode == LexerMode::DOUBLE_QUOTE_RAW_STRING && peek() == '"')) {
                advance();
                break;
            }

            advance();
        }

        mode = LexerMode::DEFAULT;
        return {
            TokenKind::STRING,
            value(),
            {
                .line = lastLine,
                .column = lastColumn,
                .offset = lastOffset,
                .length = value().size(),
            },
        };
    }

    Token Lexer::scanVanillaCommand() {
        while (!newline()) {
            if (eof()) {
                mode = LexerMode::DEFAULT;
                break;
            }

            if (peek() == '\\') {
                advance();
                if (peek() == '\r') advance();
                if (peek() == '\n') advance();
                continue;
            }

            advance();
        }

        return {
            TokenKind::VANILLA_COMMAND,
            value(),
            {
                .line = lastLine,
                .column = lastColumn,
                .offset = lastOffset,
                .length = value().size(),
            },
        };
    }

    Token Lexer::next() {
        if (mode == LexerMode::DEFAULT) {
            while (blank()) {
                advance();
            }
        }

        lastOffset = currentOffset;
        lastLine = currentLine;
        lastColumn = currentColumn;

        if (mode == LexerMode::SINGLE_QUOTE_FORMAT_STRING || mode == LexerMode::DOUBLE_QUOTE_FORMAT_STRING) {
            return scanFormatStringLiteral();
        }

        if (mode == LexerMode::VANILLA_COMMAND) {
            while (blank() || newline()) {
                advance();
            }

            lastOffset = currentOffset;
            lastLine = currentLine;
            lastColumn = currentColumn;

            if (eof()) {
                mode = LexerMode::DEFAULT;
                return scanTokenStartsWithEof();
            }

            if (peek() == '}') {
                mode = LexerMode::DEFAULT;
                return scanTokenStartsWithSpecial();
            }

            return scanVanillaCommand();
        }

        if (eof()) {
            return scanTokenStartsWithEof();
        } else if (newline()) {
            return scanTokenStartsWithNewline();
        } else if (special()) {
            return scanTokenStartsWithSpecial();
        } else if (number()) {
            return scanTokenStartsWithNumber();
        } else {
            return scanTokenStartsWithIdentifier();
        }
    }

    LexerResult Lexer::scan() {
        while (hasNext()) {
            tokens.emplace_back(next());
        }

        return { std::move(tokens) };
    }
} // namespace vnlc
