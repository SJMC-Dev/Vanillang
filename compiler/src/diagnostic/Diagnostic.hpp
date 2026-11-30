#pragma once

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
        std::string message;

        std::size_t line;
        std::size_t column;
        std::size_t offset;
        std::size_t length;

    public:
        Diagnostic(DiagnosticPhase phase, DiagnosticSeverity severity, std::string message, std::size_t line, std::size_t column, std::size_t offset, std::size_t length);

        [[nodiscard]] DiagnosticPhase getPhase() const;
        [[nodiscard]] DiagnosticSeverity getSeverity() const;
        [[nodiscard]] std::string_view getMessage() const;
        [[nodiscard]] std::size_t getLine() const;
        [[nodiscard]] std::size_t getColumn() const;
        [[nodiscard]] std::size_t getOffset() const;
        [[nodiscard]] std::size_t getLength() const;
    };
} // namespace vnlc
