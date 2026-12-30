#include "DeclarationTreeIR.hpp"
#include "ast/DeclarationNode.hpp"
#include "treeir/StatementTreeIR.hpp"
#include "treeir/TreeIR.hpp"
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace vnlc {
    DeclarationTreeIR::DeclarationTreeIR(Tag tag, const DeclarationNode& ast, const TreeIR& parent) noexcept : TreeIR(tag, ast.locate(), &parent), ast(&ast) {}

    const DeclarationNode& DeclarationTreeIR::getAST() const noexcept {
        return *ast;
    }

    const std::vector<std::unique_ptr<DeclarationTreeIR>>& DeclarationTreeIR::getDeclarations() const noexcept {
        return declarations;
    }

    const std::unordered_map<std::string, std::vector<const DeclarationTreeIR*>>& DeclarationTreeIR::getSymbols() const noexcept {
        return symbols;
    }

    std::span<const DeclarationTreeIR* const> DeclarationTreeIR::lookupLocal(std::string_view name) const {
        const auto found = symbols.find(std::string(name));
        if (found == symbols.end()) return {};
        return found->second;
    }

    DeclarationTreeIR& DeclarationTreeIR::addDeclaration(std::unique_ptr<DeclarationTreeIR>&& declaration) {
        return *declarations.emplace_back(std::move(declaration));
    }

    void DeclarationTreeIR::bindSymbol(std::string&& name, const DeclarationTreeIR& declaration) {
        symbols[std::move(name)].push_back(&declaration);
    }

    FunctionDeclarationTreeIR::FunctionDeclarationTreeIR(const FunctionDeclarationNode& ast, const TreeIR& parent) noexcept : DeclarationTreeIR(Tag::FUNCTION_DECLARATION, ast, parent) {}

    const FunctionDeclarationNode& FunctionDeclarationTreeIR::getAST() const noexcept {
        return static_cast<const FunctionDeclarationNode&>(DeclarationTreeIR::getAST());
    }

    const BlockStatementTreeIR* FunctionDeclarationTreeIR::getBody() const noexcept {
        return body.get();
    }

    void FunctionDeclarationTreeIR::setBody(std::unique_ptr<BlockStatementTreeIR>&& body) noexcept {
        this->body = std::move(body);
    }
} // namespace vnlc
