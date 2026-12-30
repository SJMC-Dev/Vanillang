#pragma once

#include "token/Token.hpp"
#include <span>
#include <string>
#include <vector>

namespace vnlc {
    class LexerResult {
    private:
        std::vector<std::vector<Token>> tokens;

    public:
        explicit LexerResult(std::vector<std::vector<Token>>&& tokens) noexcept;

        LexerResult(const LexerResult&) = delete;
        LexerResult& operator=(const LexerResult&) = delete;
        LexerResult(LexerResult&&) noexcept = default;
        LexerResult& operator=(LexerResult&&) noexcept = default;

        [[nodiscard]] std::vector<std::vector<Token>> takeTokens() noexcept;
    };

    class Lexer {
    private:
        std::span<const std::string> sources;

    public:
        Lexer() = delete;

        explicit Lexer(std::span<const std::string> sources) noexcept;

        [[nodiscard]] LexerResult scan();
    };
} // namespace vnlc
