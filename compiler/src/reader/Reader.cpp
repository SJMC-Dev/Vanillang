#include "Reader.hpp"
#include "common/Core.hpp"
#include "reader/ModuleReader.hpp"
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace vnlc {
    ReaderResult::ReaderResult(std::vector<std::string>&& sources) noexcept : sources(std::move(sources)) {}

    std::vector<std::string> ReaderResult::takeSources() noexcept {
        return std::exchange(sources, {});
    }

    Reader::Reader(std::span<const Module> modules) noexcept : modules(modules) {}

    ReaderResult Reader::read() {
        std::vector<std::string> sources(modules.size());

        for (std::size_t i = 0; i < modules.size(); i++) {
            ModuleReader reader(modules[i]);
            sources[i] = reader.read().takeSource();
        }

        return ReaderResult(std::move(sources));
    }
} // namespace vnlc
