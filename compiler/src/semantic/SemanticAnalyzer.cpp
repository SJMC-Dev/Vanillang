#include "SemanticAnalyzer.hpp"
#include "ast/ModuleNode.hpp"
#include "common/Diagnostic.hpp"
#include "semantic/BodyAnalyzer.hpp"
#include "semantic/DeclarationCollector.hpp"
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
        std::vector<std::unique_ptr<ModuleTreeIr>> irs(modules.size());
        std::vector<std::vector<Diagnostic>> errors(modules.size());
        std::vector<std::vector<Diagnostic>> warnings(modules.size());
        std::vector<std::vector<Diagnostic>> notes(modules.size());

        for (std::size_t i = 0; i < modules.size(); i++) {
            DeclarationCollector collector(*modules[i]);
            auto result = collector.collect();
            irs[i] = result.takeModule();
            errors[i] = result.takeErrors();
            warnings[i] = result.takeWarnings();
            notes[i] = result.takeNotes();
        }

        for (std::size_t i = 0; i < modules.size(); i++) {
            BodyAnalyzer analyzer(std::move(irs[i]));
            auto result = analyzer.analyze();
            irs[i] = result.takeModule();
            errors[i].append_range(result.takeErrors());
            warnings[i].append_range(result.takeWarnings());
            notes[i].append_range(result.takeNotes());
        }

        return { std::move(irs), std::move(errors), std::move(warnings), std::move(notes) };
    }
} // namespace vnlc
