#include "Session.hpp"
#include "common/Core.hpp"
#include "common/Errors.hpp"
#include "lexer/Lexer.hpp"
#include "parser/Parser.hpp"
#include "reader/Reader.hpp"
#include "semantic/SemanticAnalyzer.hpp"
#include <algorithm>
#include <ctre.hpp>
#include <format>
#include <iostream>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

namespace vnlc {
    Session::Session(Config&& config, Payload&& payload) : config(std::move(config)), payload(std::move(payload)) {
        static constexpr auto regex = ctre::match<R"(^([a-z_][a-z0-9_]*)(\.[a-z_][a-z0-9_]*)+$)">;
        for (const auto& module : this->payload.modules) {
            if (regex(module.qualifiedName)) continue;
            throw SessionError(std::format("Invalid module qualified name: {}", module.qualifiedName));
        }

        std::unordered_set<std::string_view> visited;
        for (const auto& module : this->payload.modules) {
            if (visited.emplace(module.qualifiedName).second) continue;
            throw SessionError(std::format("Duplicated module qualified name: {}", module.qualifiedName));
        }
    }

    bool Session::hasErrors() const noexcept {
        return std::ranges::any_of(errors, [](const auto& moduleErrors) { return !moduleErrors.empty(); });
    }

    void Session::printDiagnostics() const {
        const auto print = [this](const auto& diagnostics, std::string_view severity) {
            for (std::size_t i = 0; i < diagnostics.size(); i++) {
                for (const auto& diagnostic : diagnostics[i]) {
                    const auto& location = diagnostic.locate();
                    // TODO: replace std::cerr by refactored logger
                    std::cerr << std::format("{}:{}:{}: {}: {}\n", payload.modules[i].qualifiedName, location.line, location.column, severity, diagnostic.getMessage());
                }
            }
        };

        print(errors, "error");
        print(warnings, "warning");
        print(notes, "note");
    }

    void Session::read() {
        Reader reader(payload.modules);
        auto result = reader.read();
        sources = result.takeSources();
    }

    void Session::scan() {
        Lexer lexer(sources);
        auto result = lexer.scan();
        tokens = result.takeTokens();
    }

    void Session::parse() {
        Parser parser(payload.modules, tokens);
        auto result = parser.parse();
        asts = result.takeModuleNodes();
        errors = result.takeErrors();
    }

    void Session::analyze() {
        std::vector<const ModuleNode*> modules;
        modules.reserve(asts.size());
        for (const auto& ast : asts) modules.emplace_back(ast.get());

        SemanticAnalyzer analyzer(modules);
        auto result = analyzer.analyze();
        irs = result.takeModules();
        errors = result.takeErrors();
        warnings = result.takeWarnings();
        notes = result.takeNotes();
    }

    void Session::geninstir(const Module& module) {
        // TODO
    }

    void Session::optimize(const Module& module) {
        // TODO
    }

    void Session::gencode(const Module& module) {
        // TODO
    }

    void Session::run() { // multithreading will be supported later
        try {
            read();
            scan();
            if (config.mode == RunningMode::LEXEME) return;

            parse();
            if (config.mode == RunningMode::SYNTAX || hasErrors()) {
                printDiagnostics();
                return;
            }

            analyze();
            printDiagnostics();
            if (config.mode == RunningMode::SEMANTIC || hasErrors()) return;

            for (const auto& module : payload.modules) {
                geninstir(module);
                if (config.mode == RunningMode::INSTIR) continue;
                optimize(module);
                gencode(module);
            }
        } catch (const ReaderError& e) {
            // TODO: replace std::cerr by refactored logger
            std::cerr << e.what() << '\n';
        }
    }
} // namespace vnlc
