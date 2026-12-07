#include "Diagnostic.hpp"
#include "SourceLocation.hpp"

namespace vnlc {
    Diagnostic::Diagnostic(DiagnosticPhase phase, DiagnosticSeverity severity, const SourceLocation& location, std::string&& message)
        : phase(phase),
          severity(severity),
          location(location),
          message(std::move(message)) {}

    DiagnosticPhase Diagnostic::getPhase() const noexcept {
        return phase;
    }

    DiagnosticSeverity Diagnostic::getSeverity() const noexcept {
        return severity;
    }

    const SourceLocation& Diagnostic::locate() const noexcept {
        return location;
    }

    std::string_view Diagnostic::getMessage() const noexcept {
        return message;
    }
} // namespace vnlc
