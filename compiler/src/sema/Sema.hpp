#pragma once

#include "common/Diagnostic.hpp"
#include <vector>

namespace vnlc {

    class SemaResult {
    private:
        std::vector<Diagnostic> errors;
        std::vector<Diagnostic> warnings;
        std::vector<Diagnostic> notes;

    public:
        SemaResult(std::vector<Diagnostic>&& errors, std::vector<Diagnostic>&& warnings, std::vector<Diagnostic>&& notes) noexcept;

        SemaResult(const SemaResult&) = delete;
        SemaResult(SemaResult&&) noexcept = default;
        SemaResult& operator=(const SemaResult&) = delete;
        SemaResult& operator=(SemaResult&&) noexcept = default;

        [[nodiscard]] std::vector<Diagnostic> takeErrors() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeWarnings() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeNotes() noexcept;
    };

    class Sema {};
} // namespace vnlc
