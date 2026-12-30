#pragma once

#include "ast/StatementNode.hpp"
#include "treeir/TreeIR.hpp"
#include <memory>
#include <span>
#include <string_view>
#include <vector>

namespace vnlc {
    class StatementTreeIR : public TreeIR {
    private:
        const StatementNode* ast;

    protected:
        StatementTreeIR(Tag tag, const StatementNode& ast, const TreeIR& parent) noexcept;

    public:
        static constexpr Tag minTag = Tag::STATEMENT;
        static constexpr Tag maxTag = Tag::COMMAND_STATEMENT;

        StatementTreeIR() = delete;

        [[nodiscard]] const StatementNode& getAST() const noexcept override;

        [[nodiscard]] std::span<const DeclarationTreeIR* const> lookupLocal(std::string_view name) const override;
    };

    class BlockStatementTreeIR : public StatementTreeIR {
    private:
        std::vector<std::unique_ptr<StatementTreeIR>> statements; // empty if no statement

    public:
        static constexpr Tag minTag = Tag::BLOCK_STATEMENT;
        static constexpr Tag maxTag = Tag::BLOCK_STATEMENT;

        BlockStatementTreeIR() = delete;

        BlockStatementTreeIR(const BlockStatementNode& ast, const TreeIR& parent) noexcept;

        [[nodiscard]] const BlockStatementNode& getAST() const noexcept override;

        [[nodiscard]] const std::vector<std::unique_ptr<StatementTreeIR>>& getStatements() const noexcept;

        StatementTreeIR& addStatement(std::unique_ptr<StatementTreeIR>&& statement);
    };

    class CommandStatementTreeIR : public StatementTreeIR {
    public:
        static constexpr Tag minTag = Tag::COMMAND_STATEMENT;
        static constexpr Tag maxTag = Tag::COMMAND_STATEMENT;

        CommandStatementTreeIR() = delete;

        CommandStatementTreeIR(const CommandStatementNode& ast, const TreeIR& parent) noexcept;

        [[nodiscard]] const CommandStatementNode& getAST() const noexcept override;
    };
} // namespace vnlc
