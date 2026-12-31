#pragma once

#include "SourceLocation.hpp"
#include <cstdint>
#include <string>
#include <string_view>

namespace vnlc {
    enum class DiagnosticSeverity : std::uint8_t {
        ERROR,
        WARNING,
        NOTE,
    };

    enum class DiagnosticPhase : std::uint8_t {
        SYNTAX,
        SEMANTIC,
        CODEGEN,
        INTERNAL,
    };

    class Diagnostic {
    private:
        DiagnosticPhase phase;
        DiagnosticSeverity severity;
        SourceLocation location;
        std::string message;

    public:
        Diagnostic(DiagnosticPhase phase, DiagnosticSeverity severity, const SourceLocation& location, std::string&& message);

        [[nodiscard]] DiagnosticPhase getPhase() const noexcept;
        [[nodiscard]] DiagnosticSeverity getSeverity() const noexcept;
        [[nodiscard]] const SourceLocation& locate() const noexcept;
        [[nodiscard]] std::string_view getMessage() const noexcept;
    };
} // namespace vnlc
