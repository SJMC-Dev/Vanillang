#include "StatementTreeIr.hpp"
#include "ast/StatementNode.hpp"
#include "treeir/TreeIr.hpp"
#include <memory>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace vnlc {
    StatementTreeIr::StatementTreeIr(Tag tag, const StatementNode& ast, const TreeIr& parent) noexcept : TreeIr(tag, ast.locate(), &parent), ast(&ast) {}

    const StatementNode& StatementTreeIr::getAst() const noexcept {
        return *ast;
    }

    std::span<const DeclarationTreeIr* const> StatementTreeIr::lookupLocal(std::string_view) const {
        return {};
    }

    BlockStatementTreeIr::BlockStatementTreeIr(const BlockStatementNode& ast, const TreeIr& parent) noexcept : StatementTreeIr(Tag::BLOCK_STATEMENT, ast, parent) {}

    const BlockStatementNode& BlockStatementTreeIr::getAst() const noexcept {
        return static_cast<const BlockStatementNode&>(StatementTreeIr::getAst());
    }

    const std::vector<std::unique_ptr<StatementTreeIr>>& BlockStatementTreeIr::getStatements() const noexcept {
        return statements;
    }

    StatementTreeIr& BlockStatementTreeIr::addStatement(std::unique_ptr<StatementTreeIr>&& statement) {
        return *statements.emplace_back(std::move(statement));
    }

    CommandStatementTreeIr::CommandStatementTreeIr(const CommandStatementNode& ast, const TreeIr& parent) noexcept : StatementTreeIr(Tag::COMMAND_STATEMENT, ast, parent) {}

    const CommandStatementNode& CommandStatementTreeIr::getAst() const noexcept {
        return static_cast<const CommandStatementNode&>(StatementTreeIr::getAst());
    }
} // namespace vnlc
