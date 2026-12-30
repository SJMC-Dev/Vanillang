#pragma once

#include "ast/ModuleNode.hpp"
#include "common/Diagnostic.hpp"
#include "treeir/ModuleTreeIR.hpp"
#include <memory>
#include <span>
#include <vector>

namespace vnlc {
    class SemaResult {
    private:
        std::vector<std::unique_ptr<ModuleTreeIR>> modules;
        std::vector<std::vector<Diagnostic>> errors;   // inner vector is empty if no error in the module
        std::vector<std::vector<Diagnostic>> warnings; // inner vector is empty if no warning in the module
        std::vector<std::vector<Diagnostic>> notes;    // inner vector is empty if no note in the module

    public:
        SemaResult(
            std::vector<std::unique_ptr<ModuleTreeIR>>&& modules,
            std::vector<std::vector<Diagnostic>>&& errors,
            std::vector<std::vector<Diagnostic>>&& warnings,
            std::vector<std::vector<Diagnostic>>&& notes
        ) noexcept;

        SemaResult(const SemaResult&) = delete;
        SemaResult(SemaResult&&) noexcept = default;
        SemaResult& operator=(const SemaResult&) = delete;
        SemaResult& operator=(SemaResult&&) noexcept = default;

        [[nodiscard]] std::vector<std::unique_ptr<ModuleTreeIR>> takeModules() noexcept;
        [[nodiscard]] std::vector<std::vector<Diagnostic>> takeErrors() noexcept;
        [[nodiscard]] std::vector<std::vector<Diagnostic>> takeWarnings() noexcept;
        [[nodiscard]] std::vector<std::vector<Diagnostic>> takeNotes() noexcept;
    };

    class Sema {
    private:
        std::span<const ModuleNode* const> modules;

    public:
        Sema() = delete;

        explicit Sema(std::span<const ModuleNode* const> modules) noexcept;

        [[nodiscard]] SemaResult analyze();
    };
} // namespace vnlc
