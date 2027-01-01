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
        SEMANTIC,
        INSTIR,
    };

    namespace RunningModeUtil {
        [[nodiscard]] constexpr std::string_view toString(RunningMode mode) noexcept;
    }

    struct Module {
        std::filesystem::path root; // should be the directory of the root package
        std::string qualifiedName;  // starts with the name of the root package, file will be looked up automatically
    };

    struct Payload {
        std::vector<Module> modules;
    };

    struct Config {
        std::string minecraftVersion;
        std::string currentNamespace;
        RunningMode mode;
        std::filesystem::path outputDirectory; // empty if not specified
    };
} // namespace vnlc

#include "Core.ipp"