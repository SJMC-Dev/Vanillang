#pragma once

#include "ast/ModuleNode.hpp"
#include "common/Diagnostic.hpp"
#include "treeir/ModuleTreeIr.hpp"
#include <memory>
#include <span>
#include <vector>

namespace vnlc {
    class SemanticAnalyzerResult {
    private:
        std::vector<std::unique_ptr<ModuleTreeIr>> modules;
        std::vector<std::vector<Diagnostic>> errors;   // inner vector is empty if no error in the module
        std::vector<std::vector<Diagnostic>> warnings; // inner vector is empty if no warning in the module
        std::vector<std::vector<Diagnostic>> notes;    // inner vector is empty if no note in the module

    public:
        SemanticAnalyzerResult(
            std::vector<std::unique_ptr<ModuleTreeIr>>&& modules,
            std::vector<std::vector<Diagnostic>>&& errors,
            std::vector<std::vector<Diagnostic>>&& warnings,
            std::vector<std::vector<Diagnostic>>&& notes
        ) noexcept;

        SemanticAnalyzerResult(const SemanticAnalyzerResult&) = delete;
        SemanticAnalyzerResult(SemanticAnalyzerResult&&) noexcept = default;
        SemanticAnalyzerResult& operator=(const SemanticAnalyzerResult&) = delete;
        SemanticAnalyzerResult& operator=(SemanticAnalyzerResult&&) noexcept = default;

        [[nodiscard]] std::vector<std::unique_ptr<ModuleTreeIr>> takeModules() noexcept;
        [[nodiscard]] std::vector<std::vector<Diagnostic>> takeErrors() noexcept;
        [[nodiscard]] std::vector<std::vector<Diagnostic>> takeWarnings() noexcept;
        [[nodiscard]] std::vector<std::vector<Diagnostic>> takeNotes() noexcept;
    };

    class SemanticAnalyzer {
    private:
        std::span<const ModuleNode* const> modules;

    public:
        SemanticAnalyzer() = delete;

        explicit SemanticAnalyzer(std::span<const ModuleNode* const> modules) noexcept;

        [[nodiscard]] SemanticAnalyzerResult analyze();
    };
} // namespace vnlc
