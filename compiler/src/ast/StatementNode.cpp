#include "StatementNode.hpp"
#include <memory>
#include <utility>

namespace vnlc {
    StatementNode::StatementNode(Tag tag, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) : AstNode(tag, firstTokenLoc, lastTokenLoc) {}

    BlockStatementNode::BlockStatementNode(
        std::vector<std::unique_ptr<StatementNode>>&& statements,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc,
        std::vector<MetadataItem>&& metadataItems
    ) noexcept
        : StatementNode(Tag::BLOCK_STATEMENT, firstTokenLoc, lastTokenLoc),
          statements(std::move(statements)),
          metadataItems(std::move(metadataItems)) {}

    const std::vector<std::unique_ptr<StatementNode>>& BlockStatementNode::getStatements() const noexcept {
        return statements;
    }

    const std::vector<MetadataItem>& BlockStatementNode::getMetadataItems() const noexcept {
        return metadataItems;
    }

    AssignmentStatementNode::AssignmentStatementNode(
        AssignmentKind kind,
        std::unique_ptr<ExpressionNode>&& left,
        std::unique_ptr<ExpressionNode>&& right,
        bool includeTryKeyword,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : StatementNode(Tag::ASSIGNMENT_STATEMENT, firstTokenLoc, lastTokenLoc),
          kind(kind),
          left(std::move(left)),
          right(std::move(right)),
          includeTryKeyword(includeTryKeyword) {}

    AssignmentKind AssignmentStatementNode::getKind() const noexcept {
        return kind;
    }

    const ExpressionNode& AssignmentStatementNode::getLeft() const noexcept {
        return *left;
    }

    const ExpressionNode& AssignmentStatementNode::getRight() const noexcept {
        return *right;
    }

    bool AssignmentStatementNode::doesIncludeTryKeyword() const noexcept {
        return includeTryKeyword;
    }

    ExpressionStatementNode::ExpressionStatementNode(
        std::unique_ptr<ExpressionNode>&& expression,
        bool includeTryKeyword,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : StatementNode(Tag::EXPRESSION_STATEMENT, firstTokenLoc, lastTokenLoc),
          expression(std::move(expression)),
          includeTryKeyword(includeTryKeyword) {}

    const ExpressionNode& ExpressionStatementNode::getExpression() const noexcept {
        return *expression;
    }

    bool ExpressionStatementNode::doesIncludeTryKeyword() const noexcept {
        return includeTryKeyword;
    }

    ValueDeclarationStatementNode::ValueDeclarationStatementNode(
        std::unique_ptr<ValueDeclarationNode>&& declaration,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : StatementNode(Tag::VALUE_DECLARATION_STATEMENT, firstTokenLoc, lastTokenLoc),
          declaration(std::move(declaration)) {}

    const ValueDeclarationNode& ValueDeclarationStatementNode::getDeclaration() const noexcept {
        return *declaration;
    }

    CommandStatementNode::CommandStatementNode(std::vector<std::vector<CommandPartItem>>&& parts, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : StatementNode(Tag::COMMAND_STATEMENT, firstTokenLoc, lastTokenLoc),
          parts(std::move(parts)) {}

    const std::vector<std::vector<CommandPartItem>>& CommandStatementNode::getParts() const noexcept {
        return parts;
    }

    ControlFlowStatementNode::ControlFlowStatementNode(Tag tag, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : StatementNode(tag, firstTokenLoc, lastTokenLoc) {}

    IfStatementNode::IfStatementNode(
        std::unique_ptr<ExpressionNode>&& conditionExpression,
        std::unique_ptr<StatementNode>&& thenBranch,
        std::unique_ptr<StatementNode>&& elseBranch,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ControlFlowStatementNode(Tag::IF_STATEMENT, firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionExpression)),
          thenBranch(std::move(thenBranch)),
          elseBranch(std::move(elseBranch)) {}

    IfStatementNode::IfStatementNode(
        std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
        std::unique_ptr<StatementNode>&& thenBranch,
        std::unique_ptr<StatementNode>&& elseBranch,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ControlFlowStatementNode(Tag::IF_STATEMENT, firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionDeclaration)),
          thenBranch(std::move(thenBranch)),
          elseBranch(std::move(elseBranch)) {}

    const IfStatementNode::Condition& IfStatementNode::getCondition() const noexcept {
        return condition;
    }

    const StatementNode& IfStatementNode::getThenBranch() const noexcept {
        return *thenBranch;
    }

    const StatementNode* IfStatementNode::getElseBranch() const noexcept {
        return elseBranch.get();
    }

    UnlessStatementNode::UnlessStatementNode(
        std::unique_ptr<ExpressionNode>&& conditionExpression,
        std::unique_ptr<StatementNode>&& branch,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ControlFlowStatementNode(Tag::UNLESS_STATEMENT, firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionExpression)),
          branch(std::move(branch)) {}

    UnlessStatementNode::UnlessStatementNode(
        std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
        std::unique_ptr<StatementNode>&& branch,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ControlFlowStatementNode(Tag::UNLESS_STATEMENT, firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionDeclaration)),
          branch(std::move(branch)) {}

    const UnlessStatementNode::Condition& UnlessStatementNode::getCondition() const noexcept {
        return condition;
    }

    const StatementNode& UnlessStatementNode::getBranch() const noexcept {
        return *branch;
    }

    LoopStatementNode::LoopStatementNode(Tag tag, std::unique_ptr<IdentifierNode>&& label, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(tag, firstTokenLoc, lastTokenLoc),
          label(std::move(label)) {}

    const IdentifierNode* LoopStatementNode::getLabel() const noexcept {
        return label.get();
    }

    ForStatementNode::ForStatementNode(
        std::unique_ptr<IdentifierNode>&& label,
        std::unique_ptr<ValueDeclarationNode>&& loopVariable,
        std::unique_ptr<ExpressionNode>&& iterableExpression,
        std::unique_ptr<StatementNode>&& body,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LoopStatementNode(Tag::FOR_STATEMENT, std::move(label), firstTokenLoc, lastTokenLoc),
          loopVariable(std::move(loopVariable)),
          iterableExpression(std::move(iterableExpression)),
          body(std::move(body)) {}

    const ValueDeclarationNode& ForStatementNode::getLoopVariable() const noexcept {
        return *loopVariable;
    }

    const ExpressionNode& ForStatementNode::getIterableExpression() const noexcept {
        return *iterableExpression;
    }

    const StatementNode& ForStatementNode::getBody() const noexcept {
        return *body;
    }

    WhileStatementNode::WhileStatementNode(
        std::unique_ptr<IdentifierNode>&& label,
        std::unique_ptr<ExpressionNode>&& conditionExpression,
        std::unique_ptr<StatementNode>&& body,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LoopStatementNode(Tag::WHILE_STATEMENT, std::move(label), firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionExpression)),
          body(std::move(body)) {}

    WhileStatementNode::WhileStatementNode(
        std::unique_ptr<IdentifierNode>&& label,
        std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
        std::unique_ptr<StatementNode>&& body,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LoopStatementNode(Tag::WHILE_STATEMENT, std::move(label), firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionDeclaration)),
          body(std::move(body)) {}

    const WhileStatementNode::Condition& WhileStatementNode::getCondition() const noexcept {
        return condition;
    }

    const StatementNode& WhileStatementNode::getBody() const noexcept {
        return *body;
    }

    DoWhileStatementNode::DoWhileStatementNode(
        std::unique_ptr<IdentifierNode>&& label,
        std::unique_ptr<StatementNode>&& body,
        std::unique_ptr<ExpressionNode>&& condition,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LoopStatementNode(Tag::DO_WHILE_STATEMENT, std::move(label), firstTokenLoc, lastTokenLoc),
          body(std::move(body)),
          condition(std::move(condition)) {}

    const StatementNode& DoWhileStatementNode::getBody() const noexcept {
        return *body;
    }

    const ExpressionNode& DoWhileStatementNode::getCondition() const noexcept {
        return *condition;
    }

    SwitchStatementNode::SwitchStatementNode(
        std::unique_ptr<ExpressionNode>&& conditionExpression,
        std::vector<ExpressionMatchItem>&& expressionMatchItems,
        std::unique_ptr<StatementNode>&& defaultCaseBody,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ControlFlowStatementNode(Tag::SWITCH_STATEMENT, firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionExpression)),
          items(std::move(expressionMatchItems)),
          defaultCaseBody(std::move(defaultCaseBody)) {}

    SwitchStatementNode::SwitchStatementNode(
        std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
        std::vector<TypeMatchItem>&& typeMatchItems,
        std::unique_ptr<StatementNode>&& defaultCaseBody,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ControlFlowStatementNode(Tag::SWITCH_STATEMENT, firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionDeclaration)),
          items(std::move(typeMatchItems)),
          defaultCaseBody(std::move(defaultCaseBody)) {}

    const SwitchStatementNode::Condition& SwitchStatementNode::getCondition() const noexcept {
        return condition;
    }

    const SwitchStatementNode::Items& SwitchStatementNode::getItems() const noexcept {
        return items;
    }

    const StatementNode* SwitchStatementNode::getDefaultCaseBody() const noexcept {
        return defaultCaseBody.get();
    }

    ReturnStatementNode::ReturnStatementNode(std::unique_ptr<ExpressionNode>&& returnValue, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(Tag::RETURN_STATEMENT, firstTokenLoc, lastTokenLoc),
          returnValue(std::move(returnValue)) {}

    const ExpressionNode* ReturnStatementNode::getReturnValue() const noexcept {
        return returnValue.get();
    }

    BreakStatementNode::BreakStatementNode(std::unique_ptr<IdentifierNode>&& label, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(Tag::BREAK_STATEMENT, firstTokenLoc, lastTokenLoc),
          label(std::move(label)) {}

    const IdentifierNode* BreakStatementNode::getLabel() const noexcept {
        return label.get();
    }

    ContinueStatementNode::ContinueStatementNode(std::unique_ptr<IdentifierNode>&& label, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(Tag::CONTINUE_STATEMENT, firstTokenLoc, lastTokenLoc),
          label(std::move(label)) {}

    const IdentifierNode* ContinueStatementNode::getLabel() const noexcept {
        return label.get();
    }

    ReloadStatementNode::ReloadStatementNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(Tag::RELOAD_STATEMENT, firstTokenLoc, lastTokenLoc) {}
} // namespace vnlc
