#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace vnlc {
    enum class RunningMode : std::uint8_t {
        FULL,
        LEXEME,
        SYNTAX,
    };

    namespace RunningModeUtil {
        [[nodiscard]] std::string_view toString(RunningMode mode) noexcept;
    }

    struct Package {
        std::filesystem::path rootPath;
        std::vector<std::string> modules; // qualified names, files will be looked up automatically
    };

    struct Config {
        std::string vanillangVersion;
        std::string minecraftVersion;
        RunningMode mode;
        std::vector<Package> packages;         // assume dependencies resolved by the building system
        std::filesystem::path outputDirectory; // empty if not specified
    };
} // namespace vnlc
