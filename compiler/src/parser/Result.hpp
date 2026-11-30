#pragma once

#include "ast/AstItem.hpp"
#include "ast/DeclarationNode.hpp"
#include "ast/ExpressionNode.hpp"
#include "ast/IdentifierNode.hpp"
#include "ast/ModuleNode.hpp"
#include "ast/StatementNode.hpp"
#include "ast/TypeAnnotationNode.hpp"
#include "enum/Enum.hpp"
#include <memory>
#include <string>
#include <variant>
#include <vector>

namespace vnlc {
    struct ModuleParsingResult {
        std::unique_ptr<ModuleNode> moduleNode;
    };

    struct ImportDeclarationParsingResult {
        std::unique_ptr<ImportDeclarationNode> declaration;
    };

    struct TopIdentifierDeclarationParsingResult {
        std::unique_ptr<DeclarationNode> declaration;
    };

    struct VariableDeclarationParsingResult {
        std::unique_ptr<ValueDeclarationNode> declaration;
    };

    struct ConstantDeclarationParsingResult {
        std::unique_ptr<ValueDeclarationNode> declaration;
    };

    struct FunctionDeclarationParsingResult {
        std::unique_ptr<FunctionDeclarationNode> declaration;
    };

    struct TypeDeclarationParsingResult {
        std::unique_ptr<TypeDeclarationNode> declaration;
    };

    struct ClassDeclarationParsingResult {
        std::unique_ptr<ClassDeclarationNode> declaration;
    };

    struct InterfaceDeclarationParsingResult {
        std::unique_ptr<InterfaceDeclarationNode> declaration;
    };

    struct EnumDeclarationParsingResult {
        std::unique_ptr<EnumDeclarationNode> declaration;
    };

    struct TypeAliasDeclarationParsingResult {
        std::unique_ptr<TypeAliasDeclarationNode> declaration;
    };

    struct OpaqueDeclarationParsingResult {
        std::unique_ptr<OpaqueDeclarationNode> declaration;
    };

    struct AdditiveExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ArgumentListParsingResult {
        std::vector<std::unique_ptr<ExpressionNode>> arguments;
        std::unique_ptr<DictLiteralExpressionNode> context; // nullptr if no context argument
    };

    struct AssignmentStatementParsingResult {
        std::unique_ptr<AssignmentStatementNode> statement;
    };

    struct BitwiseAndExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct BitwiseOrExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct BitwiseXorExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct BlockStatementParsingResult {
        std::unique_ptr<BlockStatementNode> statement;
    };

    struct BooleanParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct BreakStatementParsingResult {
        std::unique_ptr<BreakStatementNode> statement;
    };

    struct ClassBodyParsingResult {
        std::vector<std::unique_ptr<DeclarationNode>> declarations;
    };

    struct ClassMemberParsingResult {
        std::unique_ptr<DeclarationNode> declaration;
    };

    struct ConditionalExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ConstructorParsingResult {
        std::unique_ptr<FunctionDeclarationNode> constructor;
    };

    struct ContinueStatementParsingResult {
        std::unique_ptr<ContinueStatementNode> statement;
    };

    struct ControlFlowStatementParsingResult {
        std::unique_ptr<ControlFlowStatementNode> statement;
    };

    struct DictEntryParsingResult {
        std::string key;
        std::unique_ptr<ExpressionNode> value;
    };

    struct DictLiteralParsingResult {
        std::unique_ptr<DictLiteralExpressionNode> expression;
    };

    struct EnumAssociatedValueListParsingResult {
        std::vector<std::unique_ptr<ValueDeclarationNode>> associatedValues;
    };

    struct EnumAssociatedValueParsingResult {
        std::unique_ptr<ValueDeclarationNode> declaration;
    };

    struct EnumBodyParsingResult {
        std::vector<std::unique_ptr<EnumMemberNode>> declarations;
    };

    struct EnumMemberParsingResult {
        std::unique_ptr<EnumMemberNode> declaration;
    };

    struct EqualityExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ExponentialExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ExpressionStatementParsingResult {
        std::unique_ptr<ExpressionStatementNode> statement;
    };

    struct ForStatementParsingResult {
        std::unique_ptr<ForStatementNode> statement;
    };

    struct FunctionBodyParsingResult {
        std::unique_ptr<BlockStatementNode> body;
    };

    struct FunctionHeaderParsingResult {
        std::unique_ptr<IdentifierNode> name;
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;
        std::unique_ptr<TypeAnnotationNode> returnType; // nullptr if the return type is omitted
    };

    struct GenericArgumentListParsingResult {
        std::vector<std::unique_ptr<TypeAnnotationNode>> arguments;
    };

    struct GenericParameterListParsingResult {
        std::vector<std::unique_ptr<IdentifierNode>> parameters;
    };

    struct IdentifierLikeParsingResult {
        std::unique_ptr<IdentifierLikeExpressionNode> expression;
    };

    struct IfStatementParsingResult {
        std::unique_ptr<IfStatementNode> statement;
    };

    struct ImportPathItemParsingResult {
        ImportPathItem paths;
    };

    struct ImportPathListParsingResult {
        std::vector<ImportPathItem> paths;
    };

    struct ImportPathParsingResult {
        ImportPathItem paths;
    };

    struct InterfaceBodyParsingResult {
        std::vector<std::unique_ptr<DeclarationNode>> declarations;
    };

    struct InterfaceMemberParsingResult {
        std::unique_ptr<DeclarationNode> declaration;
    };

    struct InterpolationParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct LetPrimaryParsingResult {
        ValueKind kind;
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<TypeAnnotationNode> type; // nullptr if no type annotation
    };

    struct ListLikeLiteralParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct LiteralParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct LogicalAndExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct LogicalOrExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct MetadataParsingResult {
        std::vector<MetadataItem> metadataItems;
    };

    struct MetadataTermParsingResult {
        MetadataItem metadataItem;
    };

    struct MultiplicativeExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct NullishCoalescingExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct OperatorDeclarationParsingResult {
        std::unique_ptr<FunctionDeclarationNode> declaration;
    };

    struct ParameterListParsingResult {
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;
    };

    struct ParameterParsingResult {
        std::unique_ptr<ValueDeclarationNode> declaration;
    };

    struct PostfixExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct PrimaryExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct PropertyParsingResult {
        std::unique_ptr<ValueDeclarationNode> declaration;
    };

    struct RangeExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct RelationalExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ReloadStatementParsingResult {
        std::unique_ptr<ReloadStatementNode> statement;
    };

    struct ReturnStatementParsingResult {
        std::unique_ptr<ReturnStatementNode> statement;
    };

    struct SelectorArgumentListParsingResult {
        std::vector<SelectorArgumentItem> arguments;
    };

    struct SelectorArgumentParsingResult {
        std::string key;
        bool negated;
        std::unique_ptr<ExpressionNode> value;
    };

    struct SelectorParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ShiftExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct StatementParsingResult {
        std::unique_ptr<StatementNode> statement;
    };

    struct StringParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct SwitchCaseParsingResult {
        std::variant<LiteralMatchItem, TypeMatchItem> item; // body of the item is nullptr since it is parsed after the switch case
    };

    struct SwitchStatementParsingResult {
        std::unique_ptr<SwitchStatementNode> statement;
    };

    struct TypeParsingResult {
        std::unique_ptr<TypeAnnotationNode> type;
    };

    struct UnaryExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct VariableDeclarationStatementParsingResult {
        std::unique_ptr<ValueDeclarationStatementNode> statement;
    };

    struct WhileStatementParsingResult {
        std::unique_ptr<WhileStatementNode> statement;
    };
} // namespace vnlc
