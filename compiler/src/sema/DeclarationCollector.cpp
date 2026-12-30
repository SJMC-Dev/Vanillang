#include "DeclarationCollector.hpp"
#include "ast/DeclarationNode.hpp"
#include "ast/ModuleNode.hpp"
#include "common/Diagnostic.hpp"
#include "common/Errors.hpp"
#include "common/SourceLocation.hpp"
#include "treeir/ModuleTreeIR.hpp"
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace vnlc {
    DeclarationCollectorResult::DeclarationCollectorResult(
        std::unique_ptr<ModuleTreeIR>&& module,
        std::vector<Diagnostic>&& errors,
        std::vector<Diagnostic>&& warnings,
        std::vector<Diagnostic>&& notes
    ) noexcept
        : module(std::move(module)),
          errors(std::move(errors)),
          warnings(std::move(warnings)),
          notes(std::move(notes)) {}

    std::unique_ptr<ModuleTreeIR> DeclarationCollectorResult::takeModule() noexcept {
        return std::exchange(module, nullptr);
    }

    std::vector<Diagnostic> DeclarationCollectorResult::takeErrors() noexcept {
        return std::exchange(errors, {});
    }

    std::vector<Diagnostic> DeclarationCollectorResult::takeWarnings() noexcept {
        return std::exchange(warnings, {});
    }

    std::vector<Diagnostic> DeclarationCollectorResult::takeNotes() noexcept {
        return std::exchange(notes, {});
    }

    DeclarationCollector::DeclarationCollector(const ModuleNode& ast) noexcept : ast(&ast) {}

    DeclarationCollectorResult DeclarationCollector::collect() {
        auto module = std::make_unique<ModuleTreeIR>(*ast);

        const auto collectAll = [&](const auto& declarations) {
            for (const auto& declaration : declarations) {
                try {
                    collectDeclaration(*declaration, *module);
                } catch (const UnsupportedError& e) {
                    reportError(e.location, e.what());
                }
            }
        };

        collectAll(ast->getImportDeclarations());
        collectAll(ast->getTopIdentifierDeclarations());

        return { std::move(module), std::move(errors), std::move(warnings), std::move(notes) };
    }

    void DeclarationCollector::collectDeclaration(const DeclarationNode& declaration, ModuleTreeIR& module) {
        // TODO
    }

    bool DeclarationCollector::checkRedeclaration(const DeclarationNode& declaration, const ModuleTreeIR& module) {
        // TODO
        return true;
    }

    void DeclarationCollector::checkEntryFunction(const FunctionDeclarationNode& function) {
        // TODO
    }

    void DeclarationCollector::reportError(const SourceLocation& location, std::string&& message) {
        errors.emplace_back(DiagnosticPhase::SEMANTIC, DiagnosticSeverity::ERROR, location, std::move(message));
    }
} // namespace vnlc
