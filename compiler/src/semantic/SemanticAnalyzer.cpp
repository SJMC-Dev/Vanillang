#include "SemanticAnalyzer.hpp"
#include "ast/ModuleNode.hpp"
#include "common/Diagnostic.hpp"
#include "treeir/ModuleTreeIr.hpp"
#include <memory>
#include <span>
#include <utility>
#include <vector>

namespace vnlc {
    SemanticAnalyzerResult::SemanticAnalyzerResult(
        std::vector<std::unique_ptr<ModuleTreeIr>>&& modules,
        std::vector<std::vector<Diagnostic>>&& errors,
        std::vector<std::vector<Diagnostic>>&& warnings,
        std::vector<std::vector<Diagnostic>>&& notes
    ) noexcept
        : modules(std::move(modules)),
          errors(std::move(errors)),
          warnings(std::move(warnings)),
          notes(std::move(notes)) {}

    std::vector<std::unique_ptr<ModuleTreeIr>> SemanticAnalyzerResult::takeModules() noexcept {
        return std::exchange(modules, {});
    }

    std::vector<std::vector<Diagnostic>> SemanticAnalyzerResult::takeErrors() noexcept {
        return std::exchange(errors, {});
    }

    std::vector<std::vector<Diagnostic>> SemanticAnalyzerResult::takeWarnings() noexcept {
        return std::exchange(warnings, {});
    }

    std::vector<std::vector<Diagnostic>> SemanticAnalyzerResult::takeNotes() noexcept {
        return std::exchange(notes, {});
    }

    SemanticAnalyzer::SemanticAnalyzer(std::span<const ModuleNode* const> modules) noexcept : modules(modules) {}

    SemanticAnalyzerResult SemanticAnalyzer::analyze() {
        // TODO
        return { {}, {}, {}, {} };
    }
} // namespace vnlc
