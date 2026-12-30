#pragma once

#include "ast/StatementNode.hpp"
#include "common/Diagnostic.hpp"
#include "common/SourceLocation.hpp"
#include "treeir/ModuleTreeIR.hpp"
#include "treeir/StatementTreeIR.hpp"
#include "treeir/TreeIR.hpp"
#include <memory>
#include <string>
#include <vector>

namespace vnlc {
    class BodyAnalyzerResult {
    private:
        std::unique_ptr<ModuleTreeIR> module;
        std::vector<Diagnostic> errors;   // empty if no error
        std::vector<Diagnostic> warnings; // empty if no warning
        std::vector<Diagnostic> notes;    // empty if no note

    public:
        BodyAnalyzerResult(std::unique_ptr<ModuleTreeIR>&& module, std::vector<Diagnostic>&& errors, std::vector<Diagnostic>&& warnings, std::vector<Diagnostic>&& notes) noexcept;

        BodyAnalyzerResult(const BodyAnalyzerResult&) = delete;
        BodyAnalyzerResult& operator=(const BodyAnalyzerResult&) = delete;
        BodyAnalyzerResult(BodyAnalyzerResult&&) noexcept = default;
        BodyAnalyzerResult& operator=(BodyAnalyzerResult&&) noexcept = default;

        [[nodiscard]] std::unique_ptr<ModuleTreeIR> takeModule() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeErrors() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeWarnings() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeNotes() noexcept;
    };

    class BodyAnalyzer {
    private:
        std::unique_ptr<ModuleTreeIR> module; // nullptr if already returned by analyze()
        std::vector<Diagnostic> errors;       // empty if no error
        std::vector<Diagnostic> warnings;     // empty if no warning
        std::vector<Diagnostic> notes;        // empty if no note

        [[nodiscard]] std::unique_ptr<StatementTreeIR> analyzeStatement(const StatementNode& statement, const TreeIR& parent);
        [[nodiscard]] std::unique_ptr<BlockStatementTreeIR> analyzeBlockStatement(const BlockStatementNode& block, const TreeIR& parent);
        [[nodiscard]] std::unique_ptr<CommandStatementTreeIR> analyzeCommandStatement(const CommandStatementNode& command, const TreeIR& parent);

        void reportError(const SourceLocation& location, std::string&& message);

    public:
        BodyAnalyzer() = delete;

        explicit BodyAnalyzer(std::unique_ptr<ModuleTreeIR>&& module) noexcept;

        [[nodiscard]] BodyAnalyzerResult analyze();
    };
} // namespace vnlc
