#include "Sema.hpp"
#include "ast/ModuleNode.hpp"
#include "common/Diagnostic.hpp"
#include "treeir/ModuleTreeIR.hpp"
#include <memory>
#include <span>
#include <utility>
#include <vector>

namespace vnlc {
    SemaResult::SemaResult(
        std::vector<std::unique_ptr<ModuleTreeIR>>&& modules,
        std::vector<std::vector<Diagnostic>>&& errors,
        std::vector<std::vector<Diagnostic>>&& warnings,
        std::vector<std::vector<Diagnostic>>&& notes
    ) noexcept
        : modules(std::move(modules)),
          errors(std::move(errors)),
          warnings(std::move(warnings)),
          notes(std::move(notes)) {}

    std::vector<std::unique_ptr<ModuleTreeIR>> SemaResult::takeModules() noexcept {
        return std::exchange(modules, {});
    }

    std::vector<std::vector<Diagnostic>> SemaResult::takeErrors() noexcept {
        return std::exchange(errors, {});
    }

    std::vector<std::vector<Diagnostic>> SemaResult::takeWarnings() noexcept {
        return std::exchange(warnings, {});
    }

    std::vector<std::vector<Diagnostic>> SemaResult::takeNotes() noexcept {
        return std::exchange(notes, {});
    }

    Sema::Sema(std::span<const ModuleNode* const> modules) noexcept : modules(modules) {}

    SemaResult Sema::analyze() {
        // TODO
        return { {}, {}, {}, {} };
    }
} // namespace vnlc
