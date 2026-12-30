#include "Lexer.hpp"
#include "lexer/ModuleLexer.hpp"
#include "token/Token.hpp"
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace vnlc {
    LexerResult::LexerResult(std::vector<std::vector<Token>>&& tokens) noexcept : tokens(std::move(tokens)) {}

    std::vector<std::vector<Token>> LexerResult::takeTokens() noexcept {
        return std::exchange(tokens, {});
    }

    Lexer::Lexer(std::span<const std::string> sources) noexcept : sources(sources) {}

    LexerResult Lexer::scan() {
        std::vector<std::vector<Token>> tokens(sources.size());

        for (std::size_t i = 0; i < sources.size(); i++) {
            ModuleLexer lexer(sources[i]);
            tokens[i] = lexer.scan().takeTokens();
        }

        return LexerResult(std::move(tokens));
    }
} // namespace vnlc
