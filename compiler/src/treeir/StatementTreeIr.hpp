#pragma once

#include "ast/StatementNode.hpp"
#include "treeir/TreeIr.hpp"
#include <memory>
#include <span>
#include <string_view>
#include <vector>

namespace vnlc {
    class StatementTreeIr : public TreeIr {
    private:
        const StatementNode* ast;

    protected:
        StatementTreeIr(Tag tag, const StatementNode& ast, const TreeIr& parent) noexcept;

    public:
        static constexpr Tag minTag = Tag::STATEMENT;
        static constexpr Tag maxTag = Tag::COMMAND_STATEMENT;

        StatementTreeIr() = delete;

        [[nodiscard]] const StatementNode& getAst() const noexcept override;

        [[nodiscard]] std::span<const DeclarationTreeIr* const> lookupLocal(std::string_view name) const override;
    };

    class BlockStatementTreeIr : public StatementTreeIr {
    private:
        std::vector<std::unique_ptr<StatementTreeIr>> statements; // empty if no statement

    public:
        static constexpr Tag minTag = Tag::BLOCK_STATEMENT;
        static constexpr Tag maxTag = Tag::BLOCK_STATEMENT;

        BlockStatementTreeIr() = delete;

        BlockStatementTreeIr(const BlockStatementNode& ast, const TreeIr& parent) noexcept;

        [[nodiscard]] const BlockStatementNode& getAst() const noexcept override;

        [[nodiscard]] const std::vector<std::unique_ptr<StatementTreeIr>>& getStatements() const noexcept;

        StatementTreeIr& addStatement(std::unique_ptr<StatementTreeIr>&& statement);
    };

    class CommandStatementTreeIr : public StatementTreeIr {
    public:
        static constexpr Tag minTag = Tag::COMMAND_STATEMENT;
        static constexpr Tag maxTag = Tag::COMMAND_STATEMENT;

        CommandStatementTreeIr() = delete;

        CommandStatementTreeIr(const CommandStatementNode& ast, const TreeIr& parent) noexcept;

        [[nodiscard]] const CommandStatementNode& getAst() const noexcept override;
    };
} // namespace vnlc
