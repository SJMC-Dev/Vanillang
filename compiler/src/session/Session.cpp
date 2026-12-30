#include "Session.hpp"
#include "common/Core.hpp"
#include "common/Errors.hpp"
#include "lexer/Lexer.hpp"
#include "parser/Parser.hpp"
#include "reader/Reader.hpp"
#include <ctre.hpp>
#include <format>
#include <iostream>
#include <string_view>
#include <unordered_set>
#include <utility>

namespace vnlc {
    Session::Session(Config&& config, Payload&& payload) : config(std::move(config)), payload(std::move(payload)) {
        static constexpr auto regex = ctre::match<R"(^([a-z_][a-z0-9_]*)(\.[a-z_][a-z0-9_]*)*$)">;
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
        diagnostics = result.takeErrors();
    }

    void Session::analyze(const Module& module) {
        // TODO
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
            if (config.mode == RunningMode::SYNTAX) return;

            for (const auto& module : payload.modules) {
                analyze(module);
                if (config.mode == RunningMode::SEMANTIC) continue;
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
