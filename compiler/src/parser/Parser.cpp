#include "Parser.hpp"
#include "ast/ModuleNode.hpp"
#include "common/Core.hpp"
#include "common/Diagnostic.hpp"
#include "parser/ModuleParser.hpp"
#include "token/Token.hpp"
#include <memory>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace vnlc {
    ParserResult::ParserResult(std::vector<std::unique_ptr<ModuleNode>>&& moduleNodes, std::vector<std::vector<Diagnostic>>&& errors) noexcept
        : moduleNodes(std::move(moduleNodes)),
          errors(std::move(errors)) {}

    std::vector<std::unique_ptr<ModuleNode>> ParserResult::takeModuleNodes() noexcept {
        return std::exchange(moduleNodes, {});
    }

    std::vector<std::vector<Diagnostic>> ParserResult::takeErrors() noexcept {
        return std::exchange(errors, {});
    }

    Parser::Parser(std::span<const Module> modules, std::span<std::vector<Token>> tokens) noexcept : modules(modules), tokens(tokens) {}

    ParserResult Parser::parse() {
        std::vector<std::unique_ptr<ModuleNode>> moduleNodes(modules.size());
        std::vector<std::vector<Diagnostic>> errors(modules.size());

        for (std::size_t i = 0; i < modules.size(); i++) {
            const std::string_view qualifiedName = modules[i].qualifiedName;
            ModuleParser parser(tokens[i], qualifiedName.substr(qualifiedName.find_last_of('.') + 1), qualifiedName);
            auto result = parser.parse();
            moduleNodes[i] = result.takeModuleNode();
            errors[i] = result.takeErrors();
        }

        return { std::move(moduleNodes), std::move(errors) };
    }
} // namespace vnlc
