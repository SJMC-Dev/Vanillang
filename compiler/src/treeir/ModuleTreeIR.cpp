#include "ModuleTreeIR.hpp"
#include "ast/ModuleNode.hpp"
#include "treeir/DeclarationTreeIR.hpp"
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace vnlc {
    ModuleTreeIR::ModuleTreeIR(const ModuleNode& ast) : TreeIR(Tag::MODULE, ast.locate()), ast(&ast), fullName(ast.getFullName()) {}

    const ModuleNode& ModuleTreeIR::getAST() const noexcept {
        return *ast;
    }

    std::string_view ModuleTreeIR::getFullName() const noexcept {
        return fullName;
    }

    const std::vector<std::unique_ptr<DeclarationTreeIR>>& ModuleTreeIR::getDeclarations() const noexcept {
        return declarations;
    }

    const std::unordered_map<std::string, std::vector<const DeclarationTreeIR*>>& ModuleTreeIR::getSymbols() const noexcept {
        return symbols;
    }

    std::span<const DeclarationTreeIR* const> ModuleTreeIR::lookupLocal(std::string_view name) const {
        const auto found = symbols.find(std::string(name));
        if (found == symbols.end()) return {};
        return found->second;
    }

    std::span<const DeclarationTreeIR* const> ModuleTreeIR::lookup(std::string_view name) const {
        return lookupLocal(name);
    }

    DeclarationTreeIR& ModuleTreeIR::addDeclaration(std::unique_ptr<DeclarationTreeIR>&& declaration) {
        return *declarations.emplace_back(std::move(declaration));
    }

    void ModuleTreeIR::bindSymbol(std::string&& name, const DeclarationTreeIR& declaration) {
        symbols[std::move(name)].push_back(&declaration);
    }
} // namespace vnlc
