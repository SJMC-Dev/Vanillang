#pragma once

#include "common/SourceLocation.hpp"
#include <stdexcept>
#include <string_view>

namespace vnlc {
    struct SyntaxError : public std::runtime_error {
    public:
        SourceLocation location;

        SyntaxError(std::string_view message, const SourceLocation& location);
    };

    struct SessionError : public std::runtime_error {
    public:
        SessionError(std::string_view message);
    };

    struct ReaderError : public std::runtime_error {
    public:
        ReaderError(std::string_view message);
    };

    struct UnsupportedError : public std::runtime_error {
    public:
        SourceLocation location;

        UnsupportedError(std::string_view message, const SourceLocation& location);
    };
} // namespace vnlc