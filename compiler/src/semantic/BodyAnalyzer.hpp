#pragma once

#include "ast/StatementNode.hpp"
#include "common/Diagnostic.hpp"
#include "common/SourceLocation.hpp"
#include "treeir/ModuleTreeIr.hpp"
#include "treeir/StatementTreeIr.hpp"
#include "treeir/TreeIr.hpp"
#include <memory>
#include <string>
#include <vector>

namespace vnlc {
    class BodyAnalyzerResult {
    private:
        std::unique_ptr<ModuleTreeIr> module;
        std::vector<Diagnostic> errors;   // empty if no error
        std::vector<Diagnostic> warnings; // empty if no warning
        std::vector<Diagnostic> notes;    // empty if no note

    public:
        BodyAnalyzerResult(std::unique_ptr<ModuleTreeIr>&& module, std::vector<Diagnostic>&& errors, std::vector<Diagnostic>&& warnings, std::vector<Diagnostic>&& notes) noexcept;

        BodyAnalyzerResult(const BodyAnalyzerResult&) = delete;
        BodyAnalyzerResult& operator=(const BodyAnalyzerResult&) = delete;
        BodyAnalyzerResult(BodyAnalyzerResult&&) noexcept = default;
        BodyAnalyzerResult& operator=(BodyAnalyzerResult&&) noexcept = default;

        [[nodiscard]] std::unique_ptr<ModuleTreeIr> takeModule() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeErrors() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeWarnings() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeNotes() noexcept;
    };

    class BodyAnalyzer {
    private:
        std::unique_ptr<ModuleTreeIr> module; // nullptr if already returned by analyze()
        std::vector<Diagnostic> errors;       // empty if no error
        std::vector<Diagnostic> warnings;     // empty if no warning
        std::vector<Diagnostic> notes;        // empty if no note

        [[nodiscard]] std::unique_ptr<StatementTreeIr> analyzeStatement(const StatementNode& statement, const TreeIr& parent);
        [[nodiscard]] std::unique_ptr<BlockStatementTreeIr> analyzeBlockStatement(const BlockStatementNode& block, const TreeIr& parent);
        [[nodiscard]] std::unique_ptr<CommandStatementTreeIr> analyzeCommandStatement(const CommandStatementNode& command, const TreeIr& parent);

        void reportError(const SourceLocation& location, std::string&& message);

    public:
        BodyAnalyzer() = delete;

        explicit BodyAnalyzer(std::unique_ptr<ModuleTreeIr>&& module) noexcept;

        [[nodiscard]] BodyAnalyzerResult analyze();
    };
} // namespace vnlc
