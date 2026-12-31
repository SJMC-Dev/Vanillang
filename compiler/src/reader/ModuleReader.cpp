#include "ModuleReader.hpp"
#include "common/Core.hpp"
#include "common/Errors.hpp"
#include <algorithm>
#include <cctype>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <ios>
#include <string>
#include <string_view>
#include <utility>

namespace vnlc {
    namespace {
        bool isPackage(const std::filesystem::directory_entry& entry, std::string_view name) {
            return entry.is_directory() && entry.path().filename() == name;
        }

        bool isModule(const std::filesystem::directory_entry& entry, std::string_view name) {
            const auto toLower = [](unsigned char c) { return static_cast<char>(std::tolower(c)); };
            const auto extension = entry.path().extension().string();
            return entry.is_regular_file() && entry.path().stem() == name && std::ranges::equal(extension, std::string_view(".vnl"), {}, toLower, toLower);
        }
    } // namespace

    ModuleReaderResult::ModuleReaderResult(std::string&& source) noexcept : source(std::move(source)) {}

    std::string ModuleReaderResult::takeSource() noexcept {
        return std::exchange(source, {});
    }

    ModuleReader::ModuleReader(const Module& module) noexcept : module(&module) {}

    std::filesystem::path ModuleReader::findPackage() const {
        auto path = std::filesystem::canonical(module->root);

        std::string_view remaining = module->qualifiedName;
        remaining.remove_prefix(remaining.find('.') + 1);
        for (auto dot = remaining.find('.'); dot != std::string_view::npos; dot = remaining.find('.')) {
            const auto name = remaining.substr(0, dot);
            remaining.remove_prefix(dot + 1);

            bool packageFound = false;
            bool moduleFound = false;
            for (const auto& entry : std::filesystem::directory_iterator(path)) {
                if (isPackage(entry, name)) packageFound = true;
                if (isModule(entry, name)) moduleFound = true;
            }

            if (packageFound && moduleFound) {
                throw ReaderError(std::format("Name conflict: {}", name));
            }
            if (moduleFound) {
                throw ReaderError(std::format("Name {} is not a package name", name));
            }
            if (!packageFound) {
                throw ReaderError(std::format("Package {} does not exist", name));
            }

            path /= name;
        }

        return path;
    }

    std::filesystem::path ModuleReader::findModule(const std::filesystem::path& package) const {
        std::string_view name = module->qualifiedName;
        name.remove_prefix(name.find_last_of('.') + 1);

        std::filesystem::path path;
        std::size_t moduleCount = 0;
        bool packageFound = false;
        for (const auto& entry : std::filesystem::directory_iterator(package)) {
            if (isPackage(entry, name)) packageFound = true;
            if (isModule(entry, name)) {
                moduleCount++;
                path = std::filesystem::canonical(entry.path());
            }
        }

        if (packageFound && moduleCount > 0) {
            throw ReaderError(std::format("Name conflict: {}", name));
        }
        if (packageFound) {
            throw ReaderError(std::format("Name {} is not a module name", name));
        }
        if (moduleCount == 0) {
            throw ReaderError(std::format("Module {} not found", name));
        }
        if (moduleCount > 1) {
            throw ReaderError(std::format("Found multiple module: {}", name));
        }

        return path;
    }

    ModuleReaderResult ModuleReader::read() {
        try {
            const auto path = findModule(findPackage());

            std::ifstream ifs(path, std::ios::binary | std::ios::ate);
            if (!ifs) {
                throw ReaderError(std::format("Failed to open file: {}", path.string()));
            }

            std::string source(static_cast<std::size_t>(ifs.tellg()), '\0');
            ifs.seekg(0);
            ifs.read(source.data(), static_cast<std::streamsize>(source.size()));

            return ModuleReaderResult(std::move(source));
        } catch (const ReaderError&) {
            throw;
        } catch (const std::exception& e) {
            throw ReaderError(e.what());
        }
    }
} // namespace vnlc
