#pragma once

#include "ast/AstItem.hpp"
#include "ast/AstNode.hpp"
#include "ast/DeclarationNode.hpp"
#include "ast/ExpressionNode.hpp"
#include "ast/IdentifierNode.hpp"
#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include <memory>
#include <variant>
#include <vector>

namespace vnlc {
    class ValueDeclarationNode;

    class StatementNode : public AstNode {
    protected:
        StatementNode(Tag tag, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc);

    public:
        static constexpr Tag minTag = Tag::STATEMENT;
        static constexpr Tag maxTag = Tag::RELOAD_STATEMENT;

        StatementNode() = delete;
    };

    class BlockStatementNode : public StatementNode {
    private:
        std::vector<std::unique_ptr<StatementNode>> statements;

        std::vector<MetadataItem> metadataItems; // empty if no metadata

    public:
        static constexpr Tag minTag = Tag::BLOCK_STATEMENT;
        static constexpr Tag maxTag = Tag::BLOCK_STATEMENT;

        BlockStatementNode() = delete;

        BlockStatementNode(
            std::vector<std::unique_ptr<StatementNode>>&& statements,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] const std::vector<std::unique_ptr<StatementNode>>& getStatements() const noexcept;
        [[nodiscard]] const std::vector<MetadataItem>& getMetadataItems() const noexcept;
    };

    class AssignmentStatementNode : public StatementNode {
    private:
        AssignmentKind kind;

        std::unique_ptr<ExpressionNode> left;
        std::unique_ptr<ExpressionNode> right;

        bool includeTryKeyword;

    public:
        static constexpr Tag minTag = Tag::ASSIGNMENT_STATEMENT;
        static constexpr Tag maxTag = Tag::ASSIGNMENT_STATEMENT;

        AssignmentStatementNode() = delete;

        AssignmentStatementNode(
            AssignmentKind kind,
            std::unique_ptr<ExpressionNode>&& left,
            std::unique_ptr<ExpressionNode>&& right,
            bool includeTryKeyword,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] AssignmentKind getKind() const noexcept;
        [[nodiscard]] const ExpressionNode& getLeft() const noexcept;
        [[nodiscard]] const ExpressionNode& getRight() const noexcept;
        [[nodiscard]] bool doesIncludeTryKeyword() const noexcept;
    };

    class ExpressionStatementNode : public StatementNode {
    private:
        std::unique_ptr<ExpressionNode> expression;

        bool includeTryKeyword;

    public:
        static constexpr Tag minTag = Tag::EXPRESSION_STATEMENT;
        static constexpr Tag maxTag = Tag::EXPRESSION_STATEMENT;

        ExpressionStatementNode() = delete;

        ExpressionStatementNode(std::unique_ptr<ExpressionNode>&& expression, bool includeTryKeyword, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const ExpressionNode& getExpression() const noexcept;
        [[nodiscard]] bool doesIncludeTryKeyword() const noexcept;
    };

    class ValueDeclarationStatementNode : public StatementNode {
    private:
        std::unique_ptr<ValueDeclarationNode> declaration;

    public:
        static constexpr Tag minTag = Tag::VALUE_DECLARATION_STATEMENT;
        static constexpr Tag maxTag = Tag::VALUE_DECLARATION_STATEMENT;

        ValueDeclarationStatementNode() = delete;

        ValueDeclarationStatementNode(std::unique_ptr<ValueDeclarationNode>&& declaration, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const ValueDeclarationNode& getDeclaration() const noexcept;
    };

    class CommandStatementNode : public StatementNode {
    private:
        std::vector<std::vector<CommandPartItem>> parts;

    public:
        static constexpr Tag minTag = Tag::COMMAND_STATEMENT;
        static constexpr Tag maxTag = Tag::COMMAND_STATEMENT;

        CommandStatementNode() = delete;

        CommandStatementNode(std::vector<std::vector<CommandPartItem>>&& parts, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const std::vector<std::vector<CommandPartItem>>& getParts() const noexcept;
    };

    class ControlFlowStatementNode : public StatementNode {
    protected:
        ControlFlowStatementNode(Tag tag, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

    public:
        static constexpr Tag minTag = Tag::CONTROL_FLOW_STATEMENT;
        static constexpr Tag maxTag = Tag::RELOAD_STATEMENT;

        ControlFlowStatementNode() = delete;
    };

    class IfStatementNode : public ControlFlowStatementNode {
    private:
        using Condition = std::variant<std::unique_ptr<ExpressionNode>, std::unique_ptr<ValueDeclarationNode>>;

        Condition condition;
        std::unique_ptr<StatementNode> thenBranch;
        std::unique_ptr<StatementNode> elseBranch; // nullptr if no else branch

    public:
        static constexpr Tag minTag = Tag::IF_STATEMENT;
        static constexpr Tag maxTag = Tag::IF_STATEMENT;

        IfStatementNode() = delete;

        IfStatementNode(
            std::unique_ptr<ExpressionNode>&& conditionExpression,
            std::unique_ptr<StatementNode>&& thenBranch,
            std::unique_ptr<StatementNode>&& elseBranch,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        IfStatementNode(
            std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
            std::unique_ptr<StatementNode>&& thenBranch,
            std::unique_ptr<StatementNode>&& elseBranch,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const Condition& getCondition() const noexcept;
        [[nodiscard]] const StatementNode& getThenBranch() const noexcept;
        [[nodiscard]] const StatementNode* getElseBranch() const noexcept;
    };

    class UnlessStatementNode : public ControlFlowStatementNode {
    private:
        using Condition = std::variant<std::unique_ptr<ExpressionNode>, std::unique_ptr<ValueDeclarationNode>>;

        Condition condition;
        std::unique_ptr<StatementNode> branch;

    public:
        static constexpr Tag minTag = Tag::UNLESS_STATEMENT;
        static constexpr Tag maxTag = Tag::UNLESS_STATEMENT;

        UnlessStatementNode() = delete;

        UnlessStatementNode(
            std::unique_ptr<ExpressionNode>&& conditionExpression,
            std::unique_ptr<StatementNode>&& branch,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        UnlessStatementNode(
            std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
            std::unique_ptr<StatementNode>&& branch,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const Condition& getCondition() const noexcept;
        [[nodiscard]] const StatementNode& getBranch() const noexcept;
    };

    class LoopStatementNode : public ControlFlowStatementNode {
    private:
        std::unique_ptr<IdentifierNode> label; // nullptr if no label

    protected:
        LoopStatementNode(Tag tag, std::unique_ptr<IdentifierNode>&& label, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

    public:
        static constexpr Tag minTag = Tag::LOOP_STATEMENT;
        static constexpr Tag maxTag = Tag::DO_WHILE_STATEMENT;

        LoopStatementNode() = delete;

        [[nodiscard]] const IdentifierNode* getLabel() const noexcept;
    };

    class ForStatementNode : public LoopStatementNode {
    private:
        std::unique_ptr<ValueDeclarationNode> loopVariable;
        std::unique_ptr<ExpressionNode> iterableExpression;
        std::unique_ptr<StatementNode> body;

    public:
        static constexpr Tag minTag = Tag::FOR_STATEMENT;
        static constexpr Tag maxTag = Tag::FOR_STATEMENT;

        ForStatementNode() = delete;

        ForStatementNode(
            std::unique_ptr<IdentifierNode>&& label,
            std::unique_ptr<ValueDeclarationNode>&& loopVariable,
            std::unique_ptr<ExpressionNode>&& iterableExpression,
            std::unique_ptr<StatementNode>&& body,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const ValueDeclarationNode& getLoopVariable() const noexcept;
        [[nodiscard]] const ExpressionNode& getIterableExpression() const noexcept;
        [[nodiscard]] const StatementNode& getBody() const noexcept;
    };

    class WhileStatementNode : public LoopStatementNode {
    private:
        using Condition = std::variant<std::unique_ptr<ExpressionNode>, std::unique_ptr<ValueDeclarationNode>>;

        Condition condition;
        std::unique_ptr<StatementNode> body;

    public:
        static constexpr Tag minTag = Tag::WHILE_STATEMENT;
        static constexpr Tag maxTag = Tag::WHILE_STATEMENT;

        WhileStatementNode() = delete;

        WhileStatementNode(
            std::unique_ptr<IdentifierNode>&& label,
            std::unique_ptr<ExpressionNode>&& conditionExpression,
            std::unique_ptr<StatementNode>&& body,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        WhileStatementNode(
            std::unique_ptr<IdentifierNode>&& label,
            std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
            std::unique_ptr<StatementNode>&& body,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const Condition& getCondition() const noexcept;
        [[nodiscard]] const StatementNode& getBody() const noexcept;
    };

    class DoWhileStatementNode : public LoopStatementNode {
    private:
        std::unique_ptr<StatementNode> body;
        std::unique_ptr<ExpressionNode> condition;

    public:
        static constexpr Tag minTag = Tag::DO_WHILE_STATEMENT;
        static constexpr Tag maxTag = Tag::DO_WHILE_STATEMENT;

        DoWhileStatementNode() = delete;

        DoWhileStatementNode(
            std::unique_ptr<IdentifierNode>&& label,
            std::unique_ptr<StatementNode>&& body,
            std::unique_ptr<ExpressionNode>&& condition,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const StatementNode& getBody() const noexcept;
        [[nodiscard]] const ExpressionNode& getCondition() const noexcept;
    };

    class SwitchStatementNode : public ControlFlowStatementNode {
    private:
        using Condition = std::variant<std::unique_ptr<ExpressionNode>, std::unique_ptr<ValueDeclarationNode>>;
        using Items = std::variant<std::vector<ExpressionMatchItem>, std::vector<TypeMatchItem>>;

        Condition condition;
        Items items;
        std::unique_ptr<StatementNode> defaultCaseBody; // nullptr if no default case

    public:
        static constexpr Tag minTag = Tag::SWITCH_STATEMENT;
        static constexpr Tag maxTag = Tag::SWITCH_STATEMENT;

        SwitchStatementNode() = delete;

        SwitchStatementNode(
            std::unique_ptr<ExpressionNode>&& conditionExpression,
            std::vector<ExpressionMatchItem>&& expressionMatchItems,
            std::unique_ptr<StatementNode>&& defaultCaseBody,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        SwitchStatementNode(
            std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
            std::vector<TypeMatchItem>&& typeMatchItems,
            std::unique_ptr<StatementNode>&& defaultCaseBody,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const Condition& getCondition() const noexcept;
        [[nodiscard]] const Items& getItems() const noexcept;
        [[nodiscard]] const StatementNode* getDefaultCaseBody() const noexcept;
    };

    class ReturnStatementNode : public ControlFlowStatementNode {
    private:
        std::unique_ptr<ExpressionNode> returnValue; // nullptr if no return value

    public:
        static constexpr Tag minTag = Tag::RETURN_STATEMENT;
        static constexpr Tag maxTag = Tag::RETURN_STATEMENT;

        ReturnStatementNode() = delete;

        ReturnStatementNode(std::unique_ptr<ExpressionNode>&& returnValue, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const ExpressionNode* getReturnValue() const noexcept;
    };

    class BreakStatementNode : public ControlFlowStatementNode {
    private:
        std::unique_ptr<IdentifierNode> label; // nullptr if no label

    public:
        static constexpr Tag minTag = Tag::BREAK_STATEMENT;
        static constexpr Tag maxTag = Tag::BREAK_STATEMENT;

        BreakStatementNode() = delete;

        BreakStatementNode(std::unique_ptr<IdentifierNode>&& label, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const IdentifierNode* getLabel() const noexcept;
    };

    class ContinueStatementNode : public ControlFlowStatementNode {
    private:
        std::unique_ptr<IdentifierNode> label; // nullptr if no label

    public:
        static constexpr Tag minTag = Tag::CONTINUE_STATEMENT;
        static constexpr Tag maxTag = Tag::CONTINUE_STATEMENT;

        ContinueStatementNode() = delete;

        ContinueStatementNode(std::unique_ptr<IdentifierNode>&& label, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const IdentifierNode* getLabel() const noexcept;
    };

    class ReloadStatementNode : public ControlFlowStatementNode {
    public:
        static constexpr Tag minTag = Tag::RELOAD_STATEMENT;
        static constexpr Tag maxTag = Tag::RELOAD_STATEMENT;

        ReloadStatementNode() = delete;

        ReloadStatementNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;
    };
} // namespace vnlc
