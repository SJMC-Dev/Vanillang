#pragma once

#include "ast/DeclarationNode.hpp"
#include "ast/ModuleNode.hpp"
#include "common/Diagnostic.hpp"
#include "common/SourceLocation.hpp"
#include "treeir/ModuleTreeIR.hpp"
#include <memory>
#include <string>
#include <vector>

namespace vnlc {
    class DeclarationCollectorResult {
    private:
        std::unique_ptr<ModuleTreeIR> module;
        std::vector<Diagnostic> errors;   // empty if no error
        std::vector<Diagnostic> warnings; // empty if no warning
        std::vector<Diagnostic> notes;    // empty if no note

    public:
        DeclarationCollectorResult(std::unique_ptr<ModuleTreeIR>&& module, std::vector<Diagnostic>&& errors, std::vector<Diagnostic>&& warnings, std::vector<Diagnostic>&& notes) noexcept;

        DeclarationCollectorResult(const DeclarationCollectorResult&) = delete;
        DeclarationCollectorResult& operator=(const DeclarationCollectorResult&) = delete;
        DeclarationCollectorResult(DeclarationCollectorResult&&) noexcept = default;
        DeclarationCollectorResult& operator=(DeclarationCollectorResult&&) noexcept = default;

        [[nodiscard]] std::unique_ptr<ModuleTreeIR> takeModule() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeErrors() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeWarnings() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeNotes() noexcept;
    };

    class DeclarationCollector {
    private:
        const ModuleNode* ast;
        std::vector<Diagnostic> errors;   // empty if no error
        std::vector<Diagnostic> warnings; // empty if no warning
        std::vector<Diagnostic> notes;    // empty if no note

        void collectDeclaration(const DeclarationNode& declaration, ModuleTreeIR& module);
        void collectFunctionDeclaration(const FunctionDeclarationNode& function, ModuleTreeIR& module);

        [[nodiscard]] bool checkRedeclaration(const DeclarationNode& declaration, const ModuleTreeIR& module);
        void checkEntryFunction(const FunctionDeclarationNode& function);

        void reportError(const SourceLocation& location, std::string&& message);

    public:
        DeclarationCollector() = delete;

        explicit DeclarationCollector(const ModuleNode& ast) noexcept;

        [[nodiscard]] DeclarationCollectorResult collect();
    };
} // namespace vnlc
