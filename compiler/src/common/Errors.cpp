#include "Errors.hpp"
#include <stdexcept>
#include <string>
#include <string_view>

namespace vnlc {
    SyntaxError::SyntaxError(std::string_view message, const SourceLocation& location) : std::runtime_error(std::string(message)), location(location) {}
    SessionError::SessionError(std::string_view message) : std::runtime_error(std::string(message)) {}
    ReaderError::ReaderError(std::string_view message) : std::runtime_error(std::string(message)) {}
    UnsupportedError::UnsupportedError(std::string_view message, const SourceLocation& location) : std::runtime_error(std::string(message)), location(location) {}
} // namespace vnlc