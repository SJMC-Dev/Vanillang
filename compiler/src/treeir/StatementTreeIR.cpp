#include "StatementTreeIR.hpp"
#include "ast/StatementNode.hpp"
#include "treeir/TreeIR.hpp"
#include <memory>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace vnlc {
    StatementTreeIR::StatementTreeIR(Tag tag, const StatementNode& ast, const TreeIR& parent) noexcept : TreeIR(tag, ast.locate(), &parent), ast(&ast) {}

    const StatementNode& StatementTreeIR::getAST() const noexcept {
        return *ast;
    }

    std::span<const DeclarationTreeIR* const> StatementTreeIR::lookupLocal(std::string_view) const {
        return {};
    }

    BlockStatementTreeIR::BlockStatementTreeIR(const BlockStatementNode& ast, const TreeIR& parent) noexcept : StatementTreeIR(Tag::BLOCK_STATEMENT, ast, parent) {}

    const BlockStatementNode& BlockStatementTreeIR::getAST() const noexcept {
        return static_cast<const BlockStatementNode&>(StatementTreeIR::getAST());
    }

    const std::vector<std::unique_ptr<StatementTreeIR>>& BlockStatementTreeIR::getStatements() const noexcept {
        return statements;
    }

    StatementTreeIR& BlockStatementTreeIR::addStatement(std::unique_ptr<StatementTreeIR>&& statement) {
        return *statements.emplace_back(std::move(statement));
    }

    CommandStatementTreeIR::CommandStatementTreeIR(const CommandStatementNode& ast, const TreeIR& parent) noexcept : StatementTreeIR(Tag::COMMAND_STATEMENT, ast, parent) {}

    const CommandStatementNode& CommandStatementTreeIR::getAST() const noexcept {
        return static_cast<const CommandStatementNode&>(StatementTreeIR::getAST());
    }
} // namespace vnlc
