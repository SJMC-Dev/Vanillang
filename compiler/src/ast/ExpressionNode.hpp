#pragma once

#include "ast/AstItem.hpp"
#include "ast/AstNode.hpp"
#include "ast/IdentifierNode.hpp"
#include "ast/TypeAnnotationNode.hpp"
#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include <memory>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace vnlc {
    class ExpressionNode : public AstNode {
    protected:
        ExpressionNode(Tag tag, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc);

    public:
        static constexpr Tag minTag = Tag::EXPRESSION;
        static constexpr Tag maxTag = Tag::MEMBER_ACCESS_EXPRESSION;

        ExpressionNode() = delete;
    };

    class PrimaryExpressionNode : public ExpressionNode {
    protected:
        PrimaryExpressionNode(Tag tag, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

    public:
        static constexpr Tag minTag = Tag::PRIMARY_EXPRESSION;
        static constexpr Tag maxTag = Tag::SELECTOR_LITERAL_EXPRESSION;

        PrimaryExpressionNode() = delete;
    };

    class IdentifierExpressionNode : public PrimaryExpressionNode {
    private:
        std::unique_ptr<IdentifierNode> name;

    public:
        static constexpr Tag minTag = Tag::IDENTIFIER_EXPRESSION;
        static constexpr Tag maxTag = Tag::IDENTIFIER_EXPRESSION;

        IdentifierExpressionNode() = delete;

        IdentifierExpressionNode(std::unique_ptr<IdentifierNode>&& name, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const IdentifierNode& getName() const noexcept;
    };

    class GenericExpressionNode : public PrimaryExpressionNode {
    private:
        std::unique_ptr<IdentifierExpressionNode> identifier;
        std::vector<std::unique_ptr<TypeAnnotationNode>> genericArguments;

    public:
        static constexpr Tag minTag = Tag::GENERIC_EXPRESSION;
        static constexpr Tag maxTag = Tag::GENERIC_EXPRESSION;

        GenericExpressionNode() = delete;

        GenericExpressionNode(
            std::unique_ptr<IdentifierExpressionNode>&& identifier,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& genericArguments,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const IdentifierExpressionNode& getIdentifier() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getGenericArguments() const noexcept;
    };

    class KeywordExpressionNode : public PrimaryExpressionNode {
    private:
        ExpressionKeyword keyword;

    public:
        static constexpr Tag minTag = Tag::KEYWORD_EXPRESSION;
        static constexpr Tag maxTag = Tag::KEYWORD_EXPRESSION;

        KeywordExpressionNode() = delete;

        KeywordExpressionNode(ExpressionKeyword keyword, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] ExpressionKeyword getKeyword() const noexcept;
    };

    class LiteralExpressionNode : public PrimaryExpressionNode {
    protected:
        LiteralExpressionNode(Tag tag, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

    public:
        static constexpr Tag minTag = Tag::LITERAL_EXPRESSION;
        static constexpr Tag maxTag = Tag::SELECTOR_LITERAL_EXPRESSION;

        LiteralExpressionNode() = delete;
    };

    class NumberLiteralExpressionNode : public LiteralExpressionNode {
    private:
        std::string literal;

    public:
        static constexpr Tag minTag = Tag::NUMBER_LITERAL_EXPRESSION;
        static constexpr Tag maxTag = Tag::NUMBER_LITERAL_EXPRESSION;

        NumberLiteralExpressionNode() = delete;

        NumberLiteralExpressionNode(std::string_view literal, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] std::string_view getLiteral() const noexcept;
    };

    class BooleanLiteralExpressionNode : public LiteralExpressionNode {
    private:
        bool value;

    public:
        static constexpr Tag minTag = Tag::BOOLEAN_LITERAL_EXPRESSION;
        static constexpr Tag maxTag = Tag::BOOLEAN_LITERAL_EXPRESSION;

        BooleanLiteralExpressionNode() = delete;

        BooleanLiteralExpressionNode(bool value, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] bool getValue() const noexcept;
    };

    class StringLiteralExpressionNode : public LiteralExpressionNode {
    private:
        StringLiteralKind kind;
        std::vector<std::variant<std::string, std::unique_ptr<ExpressionNode>>> parts;

    public:
        static constexpr Tag minTag = Tag::STRING_LITERAL_EXPRESSION;
        static constexpr Tag maxTag = Tag::STRING_LITERAL_EXPRESSION;

        StringLiteralExpressionNode() = delete;

        StringLiteralExpressionNode(
            StringLiteralKind kind,
            std::vector<std::variant<std::string, std::unique_ptr<ExpressionNode>>>&& parts,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] StringLiteralKind getKind() const noexcept;
        [[nodiscard]] const std::vector<std::variant<std::string, std::unique_ptr<ExpressionNode>>>& getParts() const noexcept;
    };

    class ListLiteralExpressionNode : public LiteralExpressionNode {
    private:
        std::vector<std::unique_ptr<ExpressionNode>> elements;

    public:
        static constexpr Tag minTag = Tag::LIST_LITERAL_EXPRESSION;
        static constexpr Tag maxTag = Tag::LIST_LITERAL_EXPRESSION;

        ListLiteralExpressionNode() = delete;

        ListLiteralExpressionNode(std::vector<std::unique_ptr<ExpressionNode>>&& elements, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const std::vector<std::unique_ptr<ExpressionNode>>& getElements() const noexcept;
    };

    class DictLiteralExpressionNode : public LiteralExpressionNode {
    private:
        std::unordered_map<std::string, std::unique_ptr<ExpressionNode>> entries;

    public:
        static constexpr Tag minTag = Tag::DICT_LITERAL_EXPRESSION;
        static constexpr Tag maxTag = Tag::DICT_LITERAL_EXPRESSION;

        DictLiteralExpressionNode() = delete;

        DictLiteralExpressionNode(std::unordered_map<std::string, std::unique_ptr<ExpressionNode>>&& entries, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const std::unordered_map<std::string, std::unique_ptr<ExpressionNode>>& getEntries() const noexcept;
    };

    class SelectorLiteralExpressionNode : public LiteralExpressionNode {
    private:
        SelectorKind kind;
        std::vector<SelectorArgumentItem> arguments; // empty if no argument

    public:
        static constexpr Tag minTag = Tag::SELECTOR_LITERAL_EXPRESSION;
        static constexpr Tag maxTag = Tag::SELECTOR_LITERAL_EXPRESSION;

        SelectorLiteralExpressionNode() = delete;

        SelectorLiteralExpressionNode(SelectorKind kind, std::vector<SelectorArgumentItem>&& arguments, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] SelectorKind getKind() const noexcept;
        [[nodiscard]] const std::vector<SelectorArgumentItem>& getArguments() const noexcept;
    };

    class UnaryExpressionNode : public ExpressionNode {
    private:
        UnaryExpressionKind kind;
        std::unique_ptr<ExpressionNode> operand;

    public:
        static constexpr Tag minTag = Tag::UNARY_EXPRESSION;
        static constexpr Tag maxTag = Tag::UNARY_EXPRESSION;

        UnaryExpressionNode() = delete;

        UnaryExpressionNode(UnaryExpressionKind kind, std::unique_ptr<ExpressionNode>&& operand, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] UnaryExpressionKind getKind() const noexcept;
        [[nodiscard]] const ExpressionNode& getOperand() const noexcept;
    };

    class BinaryExpressionNode : public ExpressionNode {
    private:
        BinaryExpressionKind kind;

        std::unique_ptr<ExpressionNode> left;
        std::unique_ptr<ExpressionNode> right;

    public:
        static constexpr Tag minTag = Tag::BINARY_EXPRESSION;
        static constexpr Tag maxTag = Tag::BINARY_EXPRESSION;

        BinaryExpressionNode() = delete;

        BinaryExpressionNode(
            BinaryExpressionKind kind,
            std::unique_ptr<ExpressionNode>&& left,
            std::unique_ptr<ExpressionNode>&& right,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] BinaryExpressionKind getKind() const noexcept;
        [[nodiscard]] const ExpressionNode& getLeft() const noexcept;
        [[nodiscard]] const ExpressionNode& getRight() const noexcept;
    };

    class RangeExpressionNode : public ExpressionNode {
    private:
        std::unique_ptr<ExpressionNode> start; // nullptr if no start bound
        std::unique_ptr<ExpressionNode> end;   // nullptr if no end bound

    public:
        static constexpr Tag minTag = Tag::RANGE_EXPRESSION;
        static constexpr Tag maxTag = Tag::RANGE_EXPRESSION;

        RangeExpressionNode() = delete;

        RangeExpressionNode(std::unique_ptr<ExpressionNode>&& start, std::unique_ptr<ExpressionNode>&& end, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const ExpressionNode* getStart() const noexcept;
        [[nodiscard]] const ExpressionNode* getEnd() const noexcept;
    };

    class InstanceofExpressionNode : public ExpressionNode {
    private:
        std::unique_ptr<ExpressionNode> expression;
        std::unique_ptr<TypeAnnotationNode> type;

    public:
        static constexpr Tag minTag = Tag::INSTANCEOF_EXPRESSION;
        static constexpr Tag maxTag = Tag::INSTANCEOF_EXPRESSION;

        InstanceofExpressionNode() = delete;

        InstanceofExpressionNode(
            std::unique_ptr<ExpressionNode>&& expression,
            std::unique_ptr<TypeAnnotationNode>&& type,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const ExpressionNode& getExpression() const noexcept;
        [[nodiscard]] const TypeAnnotationNode& getType() const noexcept;
    };

    class ConditionalExpressionNode : public ExpressionNode {
    private:
        std::unique_ptr<ExpressionNode> condition;
        std::unique_ptr<ExpressionNode> thenExpression;
        std::unique_ptr<ExpressionNode> elseExpression;

    public:
        static constexpr Tag minTag = Tag::CONDITIONAL_EXPRESSION;
        static constexpr Tag maxTag = Tag::CONDITIONAL_EXPRESSION;

        ConditionalExpressionNode() = delete;

        ConditionalExpressionNode(
            std::unique_ptr<ExpressionNode>&& condition,
            std::unique_ptr<ExpressionNode>&& thenExpression,
            std::unique_ptr<ExpressionNode>&& elseExpression,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const ExpressionNode& getCondition() const noexcept;
        [[nodiscard]] const ExpressionNode& getThenExpression() const noexcept;
        [[nodiscard]] const ExpressionNode& getElseExpression() const noexcept;
    };

    class FunctionCallExpressionNode : public ExpressionNode {
    private:
        std::unique_ptr<ExpressionNode> callee;
        std::vector<std::unique_ptr<ExpressionNode>> arguments;

    public:
        static constexpr Tag minTag = Tag::FUNCTION_CALL_EXPRESSION;
        static constexpr Tag maxTag = Tag::FUNCTION_CALL_EXPRESSION;

        FunctionCallExpressionNode() = delete;

        FunctionCallExpressionNode(
            std::unique_ptr<ExpressionNode>&& callee,
            std::vector<std::unique_ptr<ExpressionNode>>&& arguments,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const ExpressionNode& getCallee() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<ExpressionNode>>& getArguments() const noexcept;
    };

    class SubscriptExpressionNode : public ExpressionNode {
    private:
        std::unique_ptr<ExpressionNode> object;
        std::unique_ptr<ExpressionNode> index;

    public:
        static constexpr Tag minTag = Tag::SUBSCRIPT_EXPRESSION;
        static constexpr Tag maxTag = Tag::SUBSCRIPT_EXPRESSION;

        SubscriptExpressionNode() = delete;

        SubscriptExpressionNode(
            std::unique_ptr<ExpressionNode>&& object,
            std::unique_ptr<ExpressionNode>&& index,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const ExpressionNode& getObject() const noexcept;
        [[nodiscard]] const ExpressionNode& getIndex() const noexcept;
    };

    class MemberAccessExpressionNode : public ExpressionNode {
    private:
        MemberAccessKind kind;

        std::unique_ptr<ExpressionNode> object;
        std::unique_ptr<PrimaryExpressionNode> member;

    public:
        static constexpr Tag minTag = Tag::MEMBER_ACCESS_EXPRESSION;
        static constexpr Tag maxTag = Tag::MEMBER_ACCESS_EXPRESSION;

        MemberAccessExpressionNode() = delete;

        MemberAccessExpressionNode(
            MemberAccessKind kind,
            std::unique_ptr<ExpressionNode>&& object,
            std::unique_ptr<PrimaryExpressionNode>&& member,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] MemberAccessKind getKind() const noexcept;
        [[nodiscard]] const ExpressionNode& getObject() const noexcept;
        [[nodiscard]] const PrimaryExpressionNode& getMember() const noexcept;
    };
} // namespace vnlc
