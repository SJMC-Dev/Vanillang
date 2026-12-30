#include "DeclarationTreeIr.hpp"
#include "ast/DeclarationNode.hpp"
#include "treeir/StatementTreeIr.hpp"
#include "treeir/TreeIr.hpp"
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace vnlc {
    DeclarationTreeIr::DeclarationTreeIr(Tag tag, const DeclarationNode& ast, const TreeIr& parent) noexcept : TreeIr(tag, ast.locate(), &parent), ast(&ast) {}

    const DeclarationNode& DeclarationTreeIr::getAst() const noexcept {
        return *ast;
    }

    const std::vector<std::unique_ptr<DeclarationTreeIr>>& DeclarationTreeIr::getDeclarations() const noexcept {
        return declarations;
    }

    const std::unordered_map<std::string, std::vector<const DeclarationTreeIr*>>& DeclarationTreeIr::getSymbols() const noexcept {
        return symbols;
    }

    std::span<const DeclarationTreeIr* const> DeclarationTreeIr::lookupLocal(std::string_view name) const {
        const auto found = symbols.find(std::string(name));
        if (found == symbols.end()) return {};
        return found->second;
    }

    DeclarationTreeIr& DeclarationTreeIr::addDeclaration(std::unique_ptr<DeclarationTreeIr>&& declaration) {
        return *declarations.emplace_back(std::move(declaration));
    }

    void DeclarationTreeIr::bindSymbol(std::string&& name, const DeclarationTreeIr& declaration) {
        symbols[std::move(name)].push_back(&declaration);
    }

    FunctionDeclarationTreeIr::FunctionDeclarationTreeIr(const FunctionDeclarationNode& ast, const TreeIr& parent) noexcept : DeclarationTreeIr(Tag::FUNCTION_DECLARATION, ast, parent) {}

    const FunctionDeclarationNode& FunctionDeclarationTreeIr::getAst() const noexcept {
        return static_cast<const FunctionDeclarationNode&>(DeclarationTreeIr::getAst());
    }

    const BlockStatementTreeIr* FunctionDeclarationTreeIr::getBody() const noexcept {
        return body.get();
    }

    void FunctionDeclarationTreeIr::setBody(std::unique_ptr<BlockStatementTreeIr>&& body) noexcept {
        this->body = std::move(body);
    }

    FunctionDeclarationTreeIr::~FunctionDeclarationTreeIr() = default;
} // namespace vnlc
