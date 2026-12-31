#include "ModuleLexer.hpp"
#include "common/SourceLocation.hpp"
#include "token/Token.hpp"
#include <algorithm>
#include <array>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

namespace vnlc {
    ModuleLexerResult::ModuleLexerResult(std::vector<Token>&& tokens) : tokens(std::move(tokens)) {}

    std::vector<Token> ModuleLexerResult::takeTokens() noexcept {
        return std::exchange(tokens, {});
    }

    ModuleLexer::ModuleLexer(std::string_view code) : code(code) {}

    char ModuleLexer::peek(std::size_t index) const noexcept {
        std::size_t target = currentOffset + index;
        if (target < code.size()) {
            return code[target];
        }

        return static_cast<char>(std::char_traits<char>::eof());
    }

    bool ModuleLexer::blank(std::size_t index) const noexcept {
        char ch = peek(index);
        return ch == ' ' || ch == '\t' || ch == '\r';
    }

    bool ModuleLexer::number(std::size_t index) const noexcept {
        char ch = peek(index);
        return ch >= '0' && ch <= '9';
    }

    bool ModuleLexer::special(std::size_t index) const noexcept {
        static constexpr std::string_view specialChars = "+-*/=!<>|&^%~?:.,;(){}[]#@$\\`\"'";

        char ch = peek(index);
        return specialChars.find(ch) != std::string_view::npos;
    }

    bool ModuleLexer::newline(std::size_t index) const noexcept {
        return peek(index) == '\n';
    }

    bool ModuleLexer::eof(std::size_t index) const noexcept {
        return peek(index) == static_cast<char>(std::char_traits<char>::eof());
    }

    bool ModuleLexer::separator(std::size_t index) const noexcept {
        return eof(index) || blank(index) || special(index) || newline(index);
    }

    bool ModuleLexer::commandBlockStart() const noexcept {
        if (mode != LexerMode::DEFAULT) return false;

        static constexpr std::array<TokenKind, 2> expectedTokens = { TokenKind::COMMAND, TokenKind::LEFT_BRACE };

        if (tokens.size() < expectedTokens.size()) return false;
        return std::ranges::equal(std::span(tokens).last<expectedTokens.size()>(), expectedTokens, {}, &Token::getKind);
    }

    bool ModuleLexer::commandEnd() const noexcept {
        std::size_t index = 0;
        while (blank(index)) index++;

        if (singleLineCommand && peek(index) == '}') {
            index++;
            while (blank(index)) index++;
        }

        return newline(index) || eof(index);
    }

    bool ModuleLexer::commandArgument() const noexcept {
        if (peek(1) != '(') return false;
        return (macroArgumentsEnabled && peek() == '$') || (placeholdersEnabled && peek() == '%');
    }

    void ModuleLexer::advance() {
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

    void ModuleLexer::rebase() {
        lastOffset = currentOffset;
        lastLine = currentLine;
        lastColumn = currentColumn;
    }

    std::string_view ModuleLexer::value() const noexcept {
        return code.substr(lastOffset, currentOffset - lastOffset);
    }

    SourceLocation ModuleLexer::location() const noexcept {
        return {
            .line = lastLine,
            .column = lastColumn,
            .offset = lastOffset,
            .length = value().size(),
        };
    }

    bool ModuleLexer::hasNext() const noexcept {
        return !exhausted;
    }

    Token ModuleLexer::scanTokenStartsWithNumber() {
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

            return { TokenKind::LEXICAL_ERROR, value(), location() };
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

        return { TokenKind::NUMBER, value(), location() };
    }

    Token ModuleLexer::scanTokenStartsWithSpecial() {
        if (peek() == '+') {
            advance();

            if (peek() == '=') {
                advance();
                return { TokenKind::PLUS_EQUAL, value(), location() };
            } else {
                return { TokenKind::PLUS, value(), location() };
            }
        } else if (peek() == '-') {
            advance();

            if (peek() == '=') {
                advance();
                return { TokenKind::MINUS_EQUAL, value(), location() };
            } else if (peek() == '>') {
                advance();
                return { TokenKind::ARROW, value(), location() };
            } else {
                return { TokenKind::MINUS, value(), location() };
            }
        } else if (peek() == '*') {
            advance();

            if (peek() == '=') {
                advance();
                return { TokenKind::ASTERISK_EQUAL, value(), location() };
            } else if (peek() == '*') {
                advance();

                if (peek() == '=') {
                    advance();
                    return { TokenKind::DOUBLE_ASTERISK_EQUAL, value(), location() };
                } else {
                    return { TokenKind::DOUBLE_ASTERISK, value(), location() };
                }
            } else {
                return { TokenKind::ASTERISK, value(), location() };
            }
        } else if (peek() == '/') {
            advance();

            if (peek() == '=') {
                advance();
                return { TokenKind::SLASH_EQUAL, value(), location() };
            } else if (peek() == '/') {
                advance();

                if (peek() == '=') {
                    advance();
                    return { TokenKind::DOUBLE_SLASH_EQUAL, value(), location() };
                } else {
                    return { TokenKind::DOUBLE_SLASH, value(), location() };
                }
            } else {
                return { TokenKind::SLASH, value(), location() };
            }
        } else if (peek() == '%') {
            advance();

            if (peek() == '=') {
                advance();
                return { TokenKind::PERCENT_EQUAL, value(), location() };
            } else {
                return { TokenKind::PERCENT, value(), location() };
            }
        } else if (peek() == '<') {
            advance();

            if (peek() == '=') {
                advance();

                if (peek() == '>') {
                    advance();
                    return { TokenKind::LEFT_ANGLE_EQUAL_RIGHT_ANGLE, value(), location() };
                } else {
                    return { TokenKind::LEFT_ANGLE_EQUAL, value(), location() };
                }
            } else if (peek() == '<') {
                advance();

                if (peek() == '=') {
                    advance();
                    return { TokenKind::DOUBLE_LEFT_ANGLE_EQUAL, value(), location() };
                } else {
                    return { TokenKind::DOUBLE_LEFT_ANGLE, value(), location() };
                }
            } else {
                return { TokenKind::LEFT_ANGLE, value(), location() };
            }
        } else if (peek() == '>') {
            advance();

            if (peek() == '=') {
                advance();
                return { TokenKind::RIGHT_ANGLE_EQUAL, value(), location() };
            } else if (peek() == '>') {
                advance();

                if (peek() == '=') {
                    advance();
                    return { TokenKind::DOUBLE_RIGHT_ANGLE_EQUAL, value(), location() };
                } else if (peek() == '>') {
                    advance();

                    if (peek() == '=') {
                        advance();
                        return { TokenKind::TRIPLE_RIGHT_ANGLE_EQUAL, value(), location() };
                    } else {
                        return { TokenKind::TRIPLE_RIGHT_ANGLE, value(), location() };
                    }
                } else {
                    return { TokenKind::DOUBLE_RIGHT_ANGLE, value(), location() };
                }
            } else {
                return { TokenKind::RIGHT_ANGLE, value(), location() };
            }
        } else if (peek() == '=') {
            advance();

            if (peek() == '=') {
                advance();

                if (peek() == '=') {
                    advance();
                    return { TokenKind::TRIPLE_EQUAL, value(), location() };
                } else {
                    return { TokenKind::DOUBLE_EQUAL, value(), location() };
                }
            } else {
                return { TokenKind::EQUAL, value(), location() };
            }
        } else if (peek() == '?') {
            advance();

            if (peek() == '?') {
                advance();

                if (peek() == '=') {
                    advance();
                    return { TokenKind::DOUBLE_QUESTION_EQUAL, value(), location() };
                } else {
                    return { TokenKind::DOUBLE_QUESTION, value(), location() };
                }
            } else if (peek() == '.' && !number(1)) {
                advance();
                return { TokenKind::QUESTION_DOT, value(), location() };
            } else {
                return { TokenKind::QUESTION, value(), location() };
            }
        } else if (peek() == '!') {
            advance();

            if (peek() == '=') {
                advance();

                if (peek() == '=') {
                    advance();
                    return { TokenKind::EXCLAMATION_DOUBLE_EQUAL, value(), location() };
                } else {
                    return { TokenKind::EXCLAMATION_EQUAL, value(), location() };
                }
            } else {
                return { TokenKind::EXCLAMATION, value(), location() };
            }
        } else if (peek() == '&') {
            advance();

            if (peek() == '&') {
                advance();
                return { TokenKind::DOUBLE_AMPERSAND, value(), location() };
            } else if (peek() == '=') {
                advance();
                return { TokenKind::AMPERSAND_EQUAL, value(), location() };
            } else {
                return { TokenKind::AMPERSAND, value(), location() };
            }
        } else if (peek() == '|') {
            advance();

            if (peek() == '|') {
                advance();
                return { TokenKind::DOUBLE_PIPE, value(), location() };
            } else if (peek() == '=') {
                advance();
                return { TokenKind::PIPE_EQUAL, value(), location() };
            } else {
                return { TokenKind::PIPE, value(), location() };
            }
        } else if (peek() == '^') {
            advance();

            if (peek() == '=') {
                advance();
                return { TokenKind::CARET_EQUAL, value(), location() };
            } else {
                return { TokenKind::CARET, value(), location() };
            }
        } else if (peek() == '~') {
            advance();
            return { TokenKind::TILDE, value(), location() };
        } else if (peek() == '.') {
            advance();

            if (peek() == '.') {
                advance();

                if (peek() == '.') {
                    advance();
                    return { TokenKind::TRIPLE_DOT, value(), location() };
                } else {
                    return { TokenKind::DOUBLE_DOT, value(), location() };
                }
            } else if (number()) {
                mode = LexerMode::NUMBER_STARTS_WITH_DOT;
                return scanTokenStartsWithNumber();
            } else {
                return { TokenKind::DOT, value(), location() };
            }
        } else if (peek() == ',') {
            advance();
            return { TokenKind::COMMA, value(), location() };
        } else if (peek() == ':') {
            advance();
            return { TokenKind::COLON, value(), location() };
        } else if (peek() == '(') {
            advance();

            if (parenthesisCounter >= 0) {
                parenthesisCounter++;
            }

            return { TokenKind::LEFT_PARENTHESIS, value(), location() };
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

            return { TokenKind::RIGHT_PARENTHESIS, value(), location() };
        } else if (peek() == '{') {
            advance();
            return { TokenKind::LEFT_BRACE, value(), location() };
        } else if (peek() == '}') {
            advance();
            return { TokenKind::RIGHT_BRACE, value(), location() };
        } else if (peek() == '[') {
            advance();
            return { TokenKind::LEFT_BRACKET, value(), location() };
        } else if (peek() == ']') {
            advance();
            return { TokenKind::RIGHT_BRACKET, value(), location() };
        } else if (peek() == '@') {
            advance();

            std::string_view selectorPrefixes = "praesn";

            if (selectorPrefixes.find(peek()) != std::string_view::npos) {
                advance();

                if (!separator()) {
                    while (!separator()) {
                        advance();
                    }

                    return { TokenKind::LEXICAL_ERROR, value(), location() };
                }

                return { TokenKind::SELECTOR_PREFIX, value(), location() };
            } else {
                while (!separator()) {
                    advance();
                }

                return { TokenKind::LEXICAL_ERROR, value(), location() };
            }
        } else if (peek() == '$') {
            advance();

            if (mode == LexerMode::INTERPOLATION_START) {
                advance();

                parenthesisCounterStack.push(parenthesisCounter);
                parenthesisCounter = 1;
                mode = LexerMode::DEFAULT;

                return { TokenKind::INTERPOLATION_START, value(), location() };
            } else {
                while (!separator()) {
                    advance();
                }

                return { TokenKind::LEXICAL_ERROR, value(), location() };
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

            return { TokenKind::LEXICAL_ERROR, value(), location() };
        }
    }

    Token ModuleLexer::scanTokenStartsWithEof() {
        advance();
        return { TokenKind::END_OF_FILE, "", location() };
    }

    Token ModuleLexer::scanTokenStartsWithIdentifier() {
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

            return { TokenKind::LEXICAL_ERROR, value(), location() };
        } else if (auto keyword = std::ranges::find(TokenKindUtil::keywords, value(), &std::pair<std::string_view, TokenKind>::first); keyword != TokenKindUtil::keywords.end()) {
            return { keyword->second, value(), location() };
        } else {
            return { TokenKind::IDENTIFIER, value(), location() };
        }
    }

    Token ModuleLexer::scanStringLiteral() {
        bool error = false;
        std::string_view escapeChars = "bfnrst\\\"'";
        std::string val;

        while (true) {
            if (eof() || newline()) {
                mode = LexerMode::DEFAULT;
                return { TokenKind::LEXICAL_ERROR, value(), location() };
            }

            if (peek() == '\\') {
                advance();
                if (peek() != '\'') val.push_back('\\');

                if (eof()) {
                    mode = LexerMode::DEFAULT;
                    return { TokenKind::LEXICAL_ERROR, value(), location() };
                }

                if (escapeChars.find(peek()) == std::string_view::npos) {
                    error = true;
                }

                std::size_t begin = currentOffset;
                advance();
                val.append(code.substr(begin, currentOffset - begin));
                continue;
            }

            if ((mode == LexerMode::SINGLE_QUOTE_STRING && peek() == '\'') || (mode == LexerMode::DOUBLE_QUOTE_STRING && peek() == '"')) {
                advance();
                break;
            }

            std::size_t begin = currentOffset;
            if (peek() == '"') val.push_back('\\'); // always use double quote in mcfunction
            advance();
            val.append(code.substr(begin, currentOffset - begin));
        }

        mode = LexerMode::DEFAULT;

        if (error) {
            return { TokenKind::LEXICAL_ERROR, value(), location() };
        }

        return { TokenKind::STRING, val, location() };
    }

    Token ModuleLexer::scanFormatStringLiteral() {
        bool error = false;
        std::string_view escapeChars = "bfnrst\\\"'$";
        std::string val;

        while (true) {
            if (eof() || newline()) {
                mode = LexerMode::DEFAULT;
                return { TokenKind::LEXICAL_ERROR, value(), location() };
            }

            if (peek() == '\\') {
                advance();
                if (peek() != '\'' && peek() != '$') val.push_back('\\');

                if (eof()) {
                    mode = LexerMode::DEFAULT;
                    return { TokenKind::LEXICAL_ERROR, value(), location() };
                }

                if (escapeChars.find(peek()) == std::string_view::npos) {
                    error = true;
                }

                std::size_t begin = currentOffset;
                advance();
                val.append(code.substr(begin, currentOffset - begin));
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

            std::size_t begin = currentOffset;
            if (peek() == '"') val.push_back('\\'); // always use double quote in mcfunction
            advance();
            val.append(code.substr(begin, currentOffset - begin));
        }

        if (error) {
            return { TokenKind::LEXICAL_ERROR, value(), location() };
        }

        return { TokenKind::STRING, val, location() };
    }

    Token ModuleLexer::scanRawStringLiteral() {
        std::string val;

        while (true) {
            if (eof() || newline()) {
                mode = LexerMode::DEFAULT;
                return { TokenKind::LEXICAL_ERROR, value(), location() };
            }

            if ((mode == LexerMode::SINGLE_QUOTE_RAW_STRING && peek() == '\'') || (mode == LexerMode::DOUBLE_QUOTE_RAW_STRING && peek() == '"')) {
                advance();
                break;
            }

            std::size_t begin = currentOffset;
            if (peek() == '\\' || peek() == '"') val.push_back('\\');
            advance();
            val.append(code.substr(begin, currentOffset - begin));
        }

        mode = LexerMode::DEFAULT;
        return { TokenKind::STRING, val, location() };
    }

    Token ModuleLexer::scanVanillaCommand() {
        if (mode == LexerMode::VANILLA_COMMAND) {
            mode = LexerMode::VANILLA_COMMAND_PART;

            placeholdersEnabled = peek() == '%';
            if (placeholdersEnabled) advance();
            macroArgumentsEnabled = peek() == '$';
            if (macroArgumentsEnabled) advance();

            if (singleLineCommand) singleLineCommandScanned = true;
        }

        while (!commandEnd() && !commandArgument()) {
            if (peek() == '\\' && !singleLineCommand) {
                advance();
                if (peek() == '\r') advance();
                if (peek() == '\n') advance();
                continue;
            }

            advance();
        }

        return { TokenKind::VANILLA_COMMAND, value(), location() };
    }

    Token ModuleLexer::scanVanillaCommandArgument() {
        const auto kind = peek() == '$' ? TokenKind::VANILLA_MACRO_ARGUMENT : TokenKind::EXPANDED_PLACEHOLDER;
        advance();
        advance();

        while (peek() != ')') {
            if (commandEnd()) {
                return { TokenKind::LEXICAL_ERROR, value(), location() };
            }

            advance();
        }
        advance();

        return { kind, value().substr(2, value().size() - 3), location() };
    }

    void ModuleLexer::skipNewline() {
        newlineSkipped = true;
        advance();
    }

    void ModuleLexer::collectComment() {
        rebase();
        advance();

        if (peek() == '*') {
            advance();

            while (!eof()) {
                if (peek() == '*' && peek(1) == '#') {
                    advance();
                    advance();
                    break;
                }

                advance();
            }

            pendingComments.emplace_back(value());
            return;
        }

        while (!eof() && !newline() && peek() != '\r') {
            advance();
        }
        pendingComments.emplace_back(value());
        return;
    }

    Token ModuleLexer::next() {
        if (mode == LexerMode::DEFAULT) {
            while (blank() || newline() || peek() == '#') {
                if (newline()) {
                    skipNewline();
                    continue;
                }

                if (peek() == '#') {
                    collectComment();
                    continue;
                }

                advance();
            }
        } else if (mode == LexerMode::VANILLA_COMMAND) {
            while (blank() || newline()) {
                if (newline()) {
                    skipNewline();
                    continue;
                }

                advance();
            }
        }
        rebase();

        if (mode == LexerMode::SINGLE_QUOTE_FORMAT_STRING || mode == LexerMode::DOUBLE_QUOTE_FORMAT_STRING) {
            return scanFormatStringLiteral();
        }

        if (commandBlockStart()) {
            mode = LexerMode::VANILLA_COMMAND;
            singleLineCommand = !newlineSkipped;
            singleLineCommandScanned = false;
        }

        if (mode == LexerMode::VANILLA_COMMAND) {
            if (eof()) {
                mode = LexerMode::DEFAULT;
                return scanTokenStartsWithEof();
            }

            if (singleLineCommandScanned && newlineSkipped) {
                mode = LexerMode::DEFAULT;
                return { TokenKind::LEXICAL_ERROR, value(), location() };
            } else if (peek() == '}' && (!singleLineCommand || commandEnd())) {
                mode = LexerMode::DEFAULT;
            } else {
                return scanVanillaCommand();
            }
        }

        if (mode == LexerMode::VANILLA_COMMAND_PART) {
            if (commandEnd()) {
                mode = LexerMode::VANILLA_COMMAND;
                return { TokenKind::COMMAND_END, value(), location() };
            }

            return commandArgument() ? scanVanillaCommandArgument() : scanVanillaCommand();
        }

        if (eof()) {
            return scanTokenStartsWithEof();
        } else if (special()) {
            return scanTokenStartsWithSpecial();
        } else if (number()) {
            return scanTokenStartsWithNumber();
        } else {
            return scanTokenStartsWithIdentifier();
        }
    }

    ModuleLexerResult ModuleLexer::scan() {
        while (hasNext()) {
            newlineSkipped = false;
            auto token = next();

            if (!tokens.empty() && (token.getKind() == TokenKind::END_OF_FILE || newlineSkipped)) {
                tokens.back().setEndsWithNewlineOrEof(true);
            }

            if (token.getKind() == TokenKind::END_OF_FILE) {
                token.setEndsWithNewlineOrEof(true);
            }

            token.setPrevComments(std::exchange(pendingComments, {}));
            tokens.emplace_back(std::move(token));
        }

        return { std::move(tokens) };
    }
} // namespace vnlc
