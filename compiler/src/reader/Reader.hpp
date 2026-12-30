#pragma once

#include "common/Core.hpp"
#include <span>
#include <string>
#include <vector>

namespace vnlc {
    class ReaderResult {
    private:
        std::vector<std::string> sources;

    public:
        explicit ReaderResult(std::vector<std::string>&& sources) noexcept;

        ReaderResult(const ReaderResult&) = delete;
        ReaderResult& operator=(const ReaderResult&) = delete;
        ReaderResult(ReaderResult&&) noexcept = default;
        ReaderResult& operator=(ReaderResult&&) noexcept = default;

        [[nodiscard]] std::vector<std::string> takeSources() noexcept;
    };

    class Reader {
    private:
        std::span<const Module> modules;

    public:
        Reader() = delete;

        explicit Reader(std::span<const Module> modules) noexcept;

        [[nodiscard]] ReaderResult read();
    };
} // namespace vnlc
