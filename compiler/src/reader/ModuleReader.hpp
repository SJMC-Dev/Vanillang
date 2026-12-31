#pragma once

#include "common/Core.hpp"
#include <filesystem>
#include <string>

namespace vnlc {
    class ModuleReaderResult {
    private:
        std::string source;

    public:
        explicit ModuleReaderResult(std::string&& source) noexcept;

        ModuleReaderResult(const ModuleReaderResult&) = delete;
        ModuleReaderResult& operator=(const ModuleReaderResult&) = delete;
        ModuleReaderResult(ModuleReaderResult&&) noexcept = default;
        ModuleReaderResult& operator=(ModuleReaderResult&&) noexcept = default;

        [[nodiscard]] std::string takeSource() noexcept;
    };

    class ModuleReader {
    private:
        const Module* module;

        [[nodiscard]] std::filesystem::path findPackage() const;
        [[nodiscard]] std::filesystem::path findModule(const std::filesystem::path& package) const;

    public:
        ModuleReader() = delete;

        explicit ModuleReader(const Module& module) noexcept;

        [[nodiscard]] ModuleReaderResult read();
    };
} // namespace vnlc
