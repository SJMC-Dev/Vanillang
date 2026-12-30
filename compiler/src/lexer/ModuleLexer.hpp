#pragma once

#include "common/SourceLocation.hpp"
#include "token/Token.hpp"
#include <stack>
#include <string_view>
#include <vector>

namespace vnlc {
    class ModuleLexerResult {
    private:
        std::vector<Token> tokens;

    public:
        ModuleLexerResult(std::vector<Token>&& tokens);

        ModuleLexerResult(const ModuleLexerResult&) = delete;
        ModuleLexerResult& operator=(const ModuleLexerResult&) = delete;
        ModuleLexerResult(ModuleLexerResult&&) noexcept = default;
        ModuleLexerResult& operator=(ModuleLexerResult&&) noexcept = default;

        [[nodiscard]] std::vector<Token> takeTokens() noexcept;
    };

    class ModuleLexer {
    private:
        enum class LexerMode : std::uint8_t {
            DEFAULT,
            SINGLE_QUOTE_STRING,
            DOUBLE_QUOTE_STRING,
            SINGLE_QUOTE_FORMAT_STRING,
            DOUBLE_QUOTE_FORMAT_STRING,
            SINGLE_QUOTE_RAW_STRING,
            DOUBLE_QUOTE_RAW_STRING,
            NUMBER_STARTS_WITH_DOT,
            INTERPOLATION_START,
            VANILLA_COMMAND,
            VANILLA_COMMAND_PART,
        } mode = LexerMode::DEFAULT;

        std::string_view code; // UTF-8 encoded, CRLF or LF
        std::vector<Token> tokens;
        std::vector<std::string_view> pendingComments; // empty if no comment before the next token

        int parenthesisCounter = -1;
        std::stack<int> parenthesisCounterStack;
        std::stack<LexerMode> formatStringModeStack;

        std::size_t lastOffset = 0;
        std::size_t lastLine = 1;
        std::size_t lastColumn = 1;

        std::size_t currentOffset = 0;
        std::size_t currentLine = 1;
        std::size_t currentColumn = 1;

        bool exhausted = false;
        bool newlineSkipped = false;

        bool singleLineCommand = false;
        bool singleLineCommandScanned = false;
        bool macroArgumentsEnabled = false;
        bool placeholdersEnabled = false;

        void advance();
        void rebase();

        [[nodiscard]] std::string_view value() const noexcept;
        [[nodiscard]] SourceLocation location() const noexcept;

        [[nodiscard]] bool blank(std::size_t index = 0) const noexcept;
        [[nodiscard]] bool number(std::size_t index = 0) const noexcept;
        [[nodiscard]] bool special(std::size_t index = 0) const noexcept;
        [[nodiscard]] bool newline(std::size_t index = 0) const noexcept;
        [[nodiscard]] bool eof(std::size_t index = 0) const noexcept;
        [[nodiscard]] bool separator(std::size_t index = 0) const noexcept;
        [[nodiscard]] bool commandBlockStart() const noexcept;
        [[nodiscard]] bool commandEnd() const noexcept;
        [[nodiscard]] bool commandArgument() const noexcept;

        [[nodiscard]] char peek(std::size_t index = 0) const noexcept;

        [[nodiscard]] Token scanTokenStartsWithNumber();
        [[nodiscard]] Token scanTokenStartsWithSpecial();
        [[nodiscard]] Token scanTokenStartsWithEof();
        [[nodiscard]] Token scanTokenStartsWithIdentifier();
        [[nodiscard]] Token scanStringLiteral();
        [[nodiscard]] Token scanFormatStringLiteral();
        [[nodiscard]] Token scanRawStringLiteral();
        [[nodiscard]] Token scanVanillaCommand();
        [[nodiscard]] Token scanVanillaCommandArgument();

        void skipNewline();
        void collectComment();

        [[nodiscard]] bool hasNext() const noexcept;
        [[nodiscard]] Token next();

    public:
        explicit ModuleLexer(std::string_view code);

        [[nodiscard]] ModuleLexerResult scan();
    };
} // namespace vnlc
