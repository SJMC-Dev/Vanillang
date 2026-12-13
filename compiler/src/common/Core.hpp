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
        [[nodiscard]] std::string_view toString(RunningMode mode) noexcept;
    }

    struct Module {
        std::filesystem::path root; // should be the parent path of the root package
        std::string qualifiedName;  // file will be looked up automatically
    };

    struct Payload {
        std::vector<Module> modules;
    };

    struct Config {
        std::string vanillangVersion;
        std::string minecraftVersion;
        RunningMode mode;
        std::filesystem::path outputDirectory; // empty if not specified
    };
} // namespace vnlc
