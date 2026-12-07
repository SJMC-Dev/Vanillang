#include "StatementNode.hpp"
#include <memory>
#include <utility>

namespace vnlc {
    StatementNode::StatementNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) : AstNode(firstTokenLoc, lastTokenLoc) {}

    BlockStatementNode::BlockStatementNode(std::vector<std::unique_ptr<StatementNode>>&& statements, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : StatementNode(firstTokenLoc, lastTokenLoc),
          statements(std::move(statements)),
          includeMetadata(false),
          metadataItems() {}

    BlockStatementNode::BlockStatementNode(
        std::vector<std::unique_ptr<StatementNode>>&& statements,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc,
        std::vector<MetadataItem>&& metadataItems
    ) noexcept
        : StatementNode(firstTokenLoc, lastTokenLoc),
          statements(std::move(statements)),
          includeMetadata(true),
          metadataItems(std::move(metadataItems)) {}

    const std::vector<std::unique_ptr<StatementNode>>& BlockStatementNode::getStatements() const noexcept {
        return statements;
    }

    bool BlockStatementNode::doesIncludeMetadata() const noexcept {
        return includeMetadata;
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
        : StatementNode(firstTokenLoc, lastTokenLoc),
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
        : StatementNode(firstTokenLoc, lastTokenLoc),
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
        : StatementNode(firstTokenLoc, lastTokenLoc),
          declaration(std::move(declaration)) {}

    const ValueDeclarationNode& ValueDeclarationStatementNode::getDeclaration() const noexcept {
        return *declaration;
    }

    CommandStatementNode::CommandStatementNode(
        std::string&& version,
        std::vector<std::string>&& commands,
        std::vector<std::unique_ptr<IdentifierNode>>&& macroArguments,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : StatementNode(firstTokenLoc, lastTokenLoc),
          version(std::move(version)),
          commands(std::move(commands)),
          macroArguments(std::move(macroArguments)) {}

    std::string_view CommandStatementNode::getVersion() const noexcept {
        return version;
    }

    const std::vector<std::string>& CommandStatementNode::getCommands() const noexcept {
        return commands;
    }

    const std::vector<std::unique_ptr<IdentifierNode>>& CommandStatementNode::getMacroArguments() const noexcept {
        return macroArguments;
    }

    ControlFlowStatementNode::ControlFlowStatementNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept : StatementNode(firstTokenLoc, lastTokenLoc) {}

    IfStatementNode::IfStatementNode(
        std::unique_ptr<ExpressionNode>&& conditionExpression,
        std::unique_ptr<StatementNode>&& thenBranch,
        std::unique_ptr<StatementNode>&& elseBranch,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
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
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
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

    LoopStatementNode::LoopStatementNode(std::unique_ptr<IdentifierNode>&& label, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
          label(std::move(label)) {}

    const IdentifierNode* LoopStatementNode::getLabel() const noexcept {
        return label.get();
    }

    ForStatementNode::ForStatementNode(
        std::unique_ptr<ValueDeclarationNode>&& loopVariable,
        std::unique_ptr<ExpressionNode>&& iterableExpression,
        std::unique_ptr<StatementNode>&& body,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LoopStatementNode(nullptr, firstTokenLoc, lastTokenLoc),
          loopVariable(std::move(loopVariable)),
          iterableExpression(std::move(iterableExpression)),
          body(std::move(body)) {}

    ForStatementNode::ForStatementNode(
        std::unique_ptr<IdentifierNode>&& label,
        std::unique_ptr<ValueDeclarationNode>&& loopVariable,
        std::unique_ptr<ExpressionNode>&& iterableExpression,
        std::unique_ptr<StatementNode>&& body,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LoopStatementNode(std::move(label), firstTokenLoc, lastTokenLoc),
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
        std::unique_ptr<ExpressionNode>&& conditionExpression,
        std::unique_ptr<StatementNode>&& body,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LoopStatementNode(nullptr, firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionExpression)),
          body(std::move(body)) {}

    WhileStatementNode::WhileStatementNode(
        std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
        std::unique_ptr<StatementNode>&& body,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LoopStatementNode(nullptr, firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionDeclaration)),
          body(std::move(body)) {}

    WhileStatementNode::WhileStatementNode(
        std::unique_ptr<IdentifierNode>&& label,
        std::unique_ptr<ExpressionNode>&& conditionExpression,
        std::unique_ptr<StatementNode>&& body,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LoopStatementNode(std::move(label), firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionExpression)),
          body(std::move(body)) {}

    WhileStatementNode::WhileStatementNode(
        std::unique_ptr<IdentifierNode>&& label,
        std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
        std::unique_ptr<StatementNode>&& body,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LoopStatementNode(std::move(label), firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionDeclaration)),
          body(std::move(body)) {}

    const WhileStatementNode::Condition& WhileStatementNode::getCondition() const noexcept {
        return condition;
    }

    const StatementNode& WhileStatementNode::getBody() const noexcept {
        return *body;
    }

    SwitchStatementNode::SwitchStatementNode(
        std::unique_ptr<ExpressionNode>&& conditionExpression,
        std::vector<LiteralMatchItem>&& literalMatchItems,
        std::unique_ptr<StatementNode>&& defaultCaseBody,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionExpression)),
          items(std::move(literalMatchItems)),
          defaultCaseBody(std::move(defaultCaseBody)) {}

    SwitchStatementNode::SwitchStatementNode(
        std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
        std::vector<LiteralMatchItem>&& literalMatchItems,
        std::unique_ptr<StatementNode>&& defaultCaseBody,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionDeclaration)),
          items(std::move(literalMatchItems)),
          defaultCaseBody(std::move(defaultCaseBody)) {}

    SwitchStatementNode::SwitchStatementNode(
        std::unique_ptr<ExpressionNode>&& conditionExpression,
        std::vector<TypeMatchItem>&& typeMatchItems,
        std::unique_ptr<StatementNode>&& defaultCaseBody,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
          condition(std::move(conditionExpression)),
          items(std::move(typeMatchItems)),
          defaultCaseBody(std::move(defaultCaseBody)) {}

    SwitchStatementNode::SwitchStatementNode(
        std::unique_ptr<ValueDeclarationNode>&& conditionDeclaration,
        std::vector<TypeMatchItem>&& typeMatchItems,
        std::unique_ptr<StatementNode>&& defaultCaseBody,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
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

    ReturnStatementNode::ReturnStatementNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
          returnValue(nullptr) {}

    ReturnStatementNode::ReturnStatementNode(std::unique_ptr<ExpressionNode>&& returnValue, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
          returnValue(std::move(returnValue)) {}

    const ExpressionNode* ReturnStatementNode::getReturnValue() const noexcept {
        return returnValue.get();
    }

    BreakStatementNode::BreakStatementNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
          label(nullptr) {}

    BreakStatementNode::BreakStatementNode(std::unique_ptr<IdentifierNode>&& label, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
          label(std::move(label)) {}

    const IdentifierNode* BreakStatementNode::getLabel() const noexcept {
        return label.get();
    }

    ContinueStatementNode::ContinueStatementNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
          label(nullptr) {}

    ContinueStatementNode::ContinueStatementNode(std::unique_ptr<IdentifierNode>&& label, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc),
          label(std::move(label)) {}

    const IdentifierNode* ContinueStatementNode::getLabel() const noexcept {
        return label.get();
    }

    ReloadStatementNode::ReloadStatementNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept : ControlFlowStatementNode(firstTokenLoc, lastTokenLoc) {}
} // namespace vnlc
