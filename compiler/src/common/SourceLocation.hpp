#pragma once

#include <cstddef>

struct SourceLocation {
    std::size_t line;
    std::size_t column;
    std::size_t offset;
    std::size_t length;
};