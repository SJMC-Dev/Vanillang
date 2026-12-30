#include "Session.hpp"
#include "common/Core.hpp"
#include "common/Errors.hpp"
#include "lexer/Lexer.hpp"
#include "parser/Parser.hpp"
#include <algorithm>
#include <cctype>
#include <ctre.hpp>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <string_view>
#include <unordered_set>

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

    void Session::read(const Module& module) {
        const auto hasExtensionIgnoringCase = [](const std::filesystem::path& path, std::string_view extension) {
            const auto toLower = [](unsigned char c) { return static_cast<char>(std::tolower(c)); };
            return std::ranges::equal(path.extension().string(), extension, {}, toLower, toLower);
        };

        std::vector<std::string_view> packageNameParts;
        std::string_view view = module.qualifiedName;
        for (std::size_t begin = 0; begin < view.size(); begin++) {
            std::size_t end = begin;
            while (end < view.size() && view[end] != '.') end++;
            packageNameParts.emplace_back(view.substr(begin, end - begin));
            begin = end;
        }
        std::string_view moduleName = packageNameParts.back();
        packageNameParts.pop_back();

        try {
            auto path = std::filesystem::canonical(module.root);
            for (const auto& namePart : packageNameParts) {
                bool packageFound = false;
                bool moduleFound = false;
                for (const auto& entry : std::filesystem::directory_iterator(path)) {
                    if (entry.is_directory() && entry.path().filename() == namePart) {
                        packageFound = true;
                    }
                    if (entry.is_regular_file() && entry.path().stem() == namePart && hasExtensionIgnoringCase(entry.path(), ".vnl")) {
                        moduleFound = true;
                    }
                }
                if (packageFound && moduleFound) {
                    throw SessionError(std::format("Name conflict: {}", namePart));
                }
                if (moduleFound) {
                    throw SessionError(std::format("Name {} is not a package name", namePart));
                }
                if (!packageFound) {
                    throw SessionError(std::format("Package {} does not exist", namePart));
                }

                path /= namePart;
            }

            std::size_t moduleCnt = 0;
            bool packageFound = false;
            for (const auto& entry : std::filesystem::directory_iterator(path)) {
                if (entry.is_directory() && entry.path().filename() == moduleName) {
                    packageFound = true;
                }
                if (entry.is_regular_file() && entry.path().stem() == moduleName && hasExtensionIgnoringCase(entry.path(), ".vnl")) {
                    moduleCnt++;
                    path = std::filesystem::canonical(entry.path());
                }
            }
            if (packageFound && moduleCnt > 0) {
                throw SessionError(std::format("Name conflict: {}", moduleName));
            }
            if (packageFound) {
                throw SessionError(std::format("Name {} is not a module name", moduleName));
            }
            if (moduleCnt == 0) {
                throw SessionError(std::format("Module {} not found", moduleName));
            }
            if (moduleCnt > 1) {
                throw SessionError(std::format("Found multiple module: {}", moduleName));
            }

            std::ifstream ifs(path, std::ios::binary | std::ios::ate);
            if (!ifs) {
                throw SessionError(std::format("Failed to open file: {}", path.string()));
            }
            std::size_t size = ifs.tellg();
            ifs.seekg(0);
            sources[view].resize(size);
            ifs.read(sources[view].data(), static_cast<std::streamsize>(size));
        } catch (const SessionError& e) {
            throw e;
        } catch (const std::exception& e) {
            throw SessionError(e.what());
        }
    }

    void Session::scan(const Module& module) {
        std::string_view view = module.qualifiedName;
        Lexer lexer(sources[view]);
        auto result = lexer.scan();
        tokens[view] = result.takeTokens();
    }

    void Session::parse(const Module& module) {
        std::string_view view = module.qualifiedName;
        Parser parser(tokens[view], view.substr(view.find_last_of('.') + 1), view);
        auto result = parser.parse();
        asts[view] = result.takeModuleNode();
        diagnostics[view].append_range(result.takeErrors());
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
            for (const auto& module : payload.modules) {
                read(module);
                scan(module);
                if (config.mode == RunningMode::LEXEME) continue;
                parse(module);
            }

            switch (config.mode) {
                case RunningMode::LEXEME:
                case RunningMode::SYNTAX:
                    return;
                default:
                    break;
            }

            for (const auto& module : payload.modules) {
                analyze(module);
                if (config.mode == RunningMode::SEMANTIC) continue;
                geninstir(module);
                if (config.mode == RunningMode::INSTIR) continue;
                optimize(module);
                gencode(module);
            }
        } catch (const SessionError& e) {
            // TODO: replace std::cerr by refactored logger
            std::cerr << e.what() << '\n';
        }
    }
} // namespace vnlc
