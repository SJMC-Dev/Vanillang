#include "ExpressionNode.hpp"
#include "common/Enums.hpp"
#include <utility>

namespace vnlc {
    ExpressionNode::ExpressionNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) : AstNode(firstTokenLoc, lastTokenLoc) {}

    PrimaryExpressionNode::PrimaryExpressionNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept : ExpressionNode(firstTokenLoc, lastTokenLoc) {}

    IdentifierLikeExpressionNode::IdentifierLikeExpressionNode(std::unique_ptr<IdentifierNode>&& name, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : PrimaryExpressionNode(firstTokenLoc, lastTokenLoc),
          name(std::move(name)),
          genericArguments() {}

    IdentifierLikeExpressionNode::IdentifierLikeExpressionNode(
        std::unique_ptr<IdentifierNode>&& name,
        std::vector<std::unique_ptr<TypeAnnotationNode>>&& genericArguments,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : PrimaryExpressionNode(firstTokenLoc, lastTokenLoc),
          name(std::move(name)),
          genericArguments(std::move(genericArguments)) {}

    const IdentifierNode& IdentifierLikeExpressionNode::getName() const noexcept {
        return *name;
    }

    const std::vector<std::unique_ptr<TypeAnnotationNode>>& IdentifierLikeExpressionNode::getGenericArguments() const noexcept {
        return genericArguments;
    }

    KeywordExpressionNode::KeywordExpressionNode(ExpressionKeyword keyword, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : PrimaryExpressionNode(firstTokenLoc, lastTokenLoc),
          keyword(keyword) {}

    ExpressionKeyword KeywordExpressionNode::getKeyword() const noexcept {
        return keyword;
    }

    LiteralExpressionNode::LiteralExpressionNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept : PrimaryExpressionNode(firstTokenLoc, lastTokenLoc) {}

    SimpleLiteralExpressionNode::SimpleLiteralExpressionNode(PrimitiveTypeKind type, std::string_view literal, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : LiteralExpressionNode(firstTokenLoc, lastTokenLoc),
          type(type),
          literal(std::string(literal)) {}

    PrimitiveTypeKind SimpleLiteralExpressionNode::getType() const noexcept {
        return type;
    }

    std::string_view SimpleLiteralExpressionNode::getLiteral() const noexcept {
        return literal;
    }

    StringLiteralExpressionNode::StringLiteralExpressionNode(
        StringLiteralKind kind,
        std::vector<std::variant<std::string, std::unique_ptr<ExpressionNode>>>&& parts,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LiteralExpressionNode(firstTokenLoc, lastTokenLoc),
          kind(kind),
          parts(std::move(parts)) {}

    StringLiteralKind StringLiteralExpressionNode::getKind() const noexcept {
        return kind;
    }

    const std::vector<std::variant<std::string, std::unique_ptr<ExpressionNode>>>& StringLiteralExpressionNode::getParts() const noexcept {
        return parts;
    }

    ListLiteralExpressionNode::ListLiteralExpressionNode(
        std::vector<std::unique_ptr<ExpressionNode>>&& elements,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LiteralExpressionNode(firstTokenLoc, lastTokenLoc),
          elements(std::move(elements)) {}

    const std::vector<std::unique_ptr<ExpressionNode>>& ListLiteralExpressionNode::getElements() const noexcept {
        return elements;
    }

    DictLiteralExpressionNode::DictLiteralExpressionNode(
        std::unordered_map<std::string, std::unique_ptr<ExpressionNode>>&& entries,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LiteralExpressionNode(firstTokenLoc, lastTokenLoc),
          entries(std::move(entries)) {}

    const std::unordered_map<std::string, std::unique_ptr<ExpressionNode>>& DictLiteralExpressionNode::getEntries() const noexcept {
        return entries;
    }

    SelectorLiteralExpressionNode::SelectorLiteralExpressionNode(
        SelectorKind kind,
        std::vector<SelectorArgumentItem>&& arguments,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : LiteralExpressionNode(firstTokenLoc, lastTokenLoc),
          kind(kind),
          arguments(std::move(arguments)) {}

    SelectorKind SelectorLiteralExpressionNode::getKind() const noexcept {
        return kind;
    }

    const std::vector<SelectorArgumentItem>& SelectorLiteralExpressionNode::getArguments() const noexcept {
        return arguments;
    }

    UnaryExpressionNode::UnaryExpressionNode(
        UnaryExpressionKind kind,
        std::unique_ptr<ExpressionNode>&& operand,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ExpressionNode(firstTokenLoc, lastTokenLoc),
          kind(kind),
          operand(std::move(operand)) {}

    UnaryExpressionKind UnaryExpressionNode::getKind() const noexcept {
        return kind;
    }

    const ExpressionNode& UnaryExpressionNode::getOperand() const noexcept {
        return *operand;
    }

    BinaryExpressionNode::BinaryExpressionNode(
        BinaryExpressionKind kind,
        std::unique_ptr<ExpressionNode>&& left,
        std::unique_ptr<ExpressionNode>&& right,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ExpressionNode(firstTokenLoc, lastTokenLoc),
          kind(kind),
          left(std::move(left)),
          right(std::move(right)) {}

    BinaryExpressionKind BinaryExpressionNode::getKind() const noexcept {
        return kind;
    }

    const ExpressionNode& BinaryExpressionNode::getLeft() const noexcept {
        return *left;
    }

    const ExpressionNode& BinaryExpressionNode::getRight() const noexcept {
        return *right;
    }

    RangeExpressionNode::RangeExpressionNode(
        std::unique_ptr<ExpressionNode>&& start,
        std::unique_ptr<ExpressionNode>&& end,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ExpressionNode(firstTokenLoc, lastTokenLoc),
          start(std::move(start)),
          end(std::move(end)) {}

    const ExpressionNode* RangeExpressionNode::getStart() const noexcept {
        return start.get();
    }

    const ExpressionNode* RangeExpressionNode::getEnd() const noexcept {
        return end.get();
    }

    InstanceofExpressionNode::InstanceofExpressionNode(
        std::unique_ptr<ExpressionNode>&& expression,
        std::unique_ptr<TypeAnnotationNode>&& type,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ExpressionNode(firstTokenLoc, lastTokenLoc),
          expression(std::move(expression)),
          type(std::move(type)) {}

    const ExpressionNode& InstanceofExpressionNode::getExpression() const noexcept {
        return *expression;
    }

    const TypeAnnotationNode& InstanceofExpressionNode::getType() const noexcept {
        return *type;
    }

    ConditionalExpressionNode::ConditionalExpressionNode(
        std::unique_ptr<ExpressionNode>&& condition,
        std::unique_ptr<ExpressionNode>&& thenExpression,
        std::unique_ptr<ExpressionNode>&& elseExpression,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ExpressionNode(firstTokenLoc, lastTokenLoc),
          condition(std::move(condition)),
          thenExpression(std::move(thenExpression)),
          elseExpression(std::move(elseExpression)) {}

    const ExpressionNode& ConditionalExpressionNode::getCondition() const noexcept {
        return *condition;
    }

    const ExpressionNode& ConditionalExpressionNode::getThenExpression() const noexcept {
        return *thenExpression;
    }

    const ExpressionNode& ConditionalExpressionNode::getElseExpression() const noexcept {
        return *elseExpression;
    }

    FunctionCallExpressionNode::FunctionCallExpressionNode(
        std::unique_ptr<ExpressionNode>&& callee,
        std::vector<std::unique_ptr<ExpressionNode>>&& arguments,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ExpressionNode(firstTokenLoc, lastTokenLoc),
          callee(std::move(callee)),
          arguments(std::move(arguments)),
          context(nullptr) {}

    FunctionCallExpressionNode::FunctionCallExpressionNode(
        std::unique_ptr<ExpressionNode>&& callee,
        std::vector<std::unique_ptr<ExpressionNode>>&& arguments,
        std::unique_ptr<DictLiteralExpressionNode>&& context,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ExpressionNode(firstTokenLoc, lastTokenLoc),
          callee(std::move(callee)),
          arguments(std::move(arguments)),
          context(std::move(context)) {}

    const ExpressionNode& FunctionCallExpressionNode::getCallee() const noexcept {
        return *callee;
    }

    const std::vector<std::unique_ptr<ExpressionNode>>& FunctionCallExpressionNode::getArguments() const noexcept {
        return arguments;
    }

    const DictLiteralExpressionNode* FunctionCallExpressionNode::getContext() const noexcept {
        return context.get();
    }

    SubscriptExpressionNode::SubscriptExpressionNode(
        std::unique_ptr<ExpressionNode>&& object,
        std::unique_ptr<ExpressionNode>&& index,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ExpressionNode(firstTokenLoc, lastTokenLoc),
          object(std::move(object)),
          index(std::move(index)) {}

    const ExpressionNode& SubscriptExpressionNode::getObject() const noexcept {
        return *object;
    }

    const ExpressionNode& SubscriptExpressionNode::getIndex() const noexcept {
        return *index;
    }

    MemberAccessExpressionNode::MemberAccessExpressionNode(
        MemberAccessKind kind,
        std::unique_ptr<ExpressionNode>&& object,
        std::unique_ptr<IdentifierLikeExpressionNode>&& member,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : ExpressionNode(firstTokenLoc, lastTokenLoc),
          kind(kind),
          object(std::move(object)),
          member(std::move(member)) {}

    MemberAccessKind MemberAccessExpressionNode::getKind() const noexcept {
        return kind;
    }

    const ExpressionNode& MemberAccessExpressionNode::getObject() const noexcept {
        return *object;
    }

    const IdentifierLikeExpressionNode& MemberAccessExpressionNode::getMember() const noexcept {
        return *member;
    }
} // namespace vnlc
