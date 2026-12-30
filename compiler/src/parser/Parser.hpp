#pragma once

#include "ast/ModuleNode.hpp"
#include "common/Core.hpp"
#include "common/Diagnostic.hpp"
#include "token/Token.hpp"
#include <memory>
#include <span>
#include <vector>

namespace vnlc {
    class ParserResult {
    private:
        std::vector<std::unique_ptr<ModuleNode>> moduleNodes; // element is nullptr if the module has a syntax error
        std::vector<std::vector<Diagnostic>> errors;          // inner vector is empty if no error in the module

    public:
        ParserResult(std::vector<std::unique_ptr<ModuleNode>>&& moduleNodes, std::vector<std::vector<Diagnostic>>&& errors) noexcept;

        ParserResult(const ParserResult&) = delete;
        ParserResult& operator=(const ParserResult&) = delete;
        ParserResult(ParserResult&&) noexcept = default;
        ParserResult& operator=(ParserResult&&) noexcept = default;

        [[nodiscard]] std::vector<std::unique_ptr<ModuleNode>> takeModuleNodes() noexcept;
        [[nodiscard]] std::vector<std::vector<Diagnostic>> takeErrors() noexcept;
    };

    class Parser {
    private:
        std::span<const Module> modules;
        std::span<std::vector<Token>> tokens;

    public:
        Parser() = delete;

        Parser(std::span<const Module> modules, std::span<std::vector<Token>> tokens) noexcept;

        [[nodiscard]] ParserResult parse();
    };
} // namespace vnlc
