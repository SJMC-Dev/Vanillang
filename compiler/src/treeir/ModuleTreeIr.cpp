#include "ModuleTreeIr.hpp"
#include "ast/ModuleNode.hpp"
#include "treeir/DeclarationTreeIr.hpp"
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace vnlc {
    ModuleTreeIr::ModuleTreeIr(const ModuleNode& ast) : TreeIr(Tag::MODULE, ast.locate(), nullptr), ast(&ast), fullName(ast.getFullName()) {}

    const ModuleNode& ModuleTreeIr::getAst() const noexcept {
        return *ast;
    }

    std::string_view ModuleTreeIr::getFullName() const noexcept {
        return fullName;
    }

    const std::vector<std::unique_ptr<DeclarationTreeIr>>& ModuleTreeIr::getDeclarations() const noexcept {
        return declarations;
    }

    const std::unordered_map<std::string, std::vector<const DeclarationTreeIr*>>& ModuleTreeIr::getSymbols() const noexcept {
        return symbols;
    }

    std::span<const DeclarationTreeIr* const> ModuleTreeIr::lookupLocal(std::string_view name) const {
        const auto found = symbols.find(std::string(name));
        if (found == symbols.end()) return {};
        return found->second;
    }

    DeclarationTreeIr& ModuleTreeIr::addDeclaration(std::unique_ptr<DeclarationTreeIr>&& declaration) {
        return *declarations.emplace_back(std::move(declaration));
    }

    void ModuleTreeIr::bindSymbol(std::string&& name, const DeclarationTreeIr& declaration) {
        symbols[std::move(name)].push_back(&declaration);
    }
} // namespace vnlc
