#pragma once

#include "ast/AstItem.hpp"
#include "ast/DeclarationNode.hpp"
#include "ast/ExpressionNode.hpp"
#include "ast/IdentifierNode.hpp"
#include "ast/ModuleNode.hpp"
#include "ast/StatementNode.hpp"
#include "ast/TypeAnnotationNode.hpp"
#include "common/Enums.hpp"
#include <memory>
#include <string>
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

    struct StructDeclarationParsingResult {
        std::unique_ptr<StructDeclarationNode> declaration;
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

    struct OpaqueDeclarationParsingResult {
        std::unique_ptr<OpaqueDeclarationNode> declaration;
    };

    struct TypeAliasDeclarationParsingResult {
        std::unique_ptr<TypeAliasDeclarationNode> declaration;
    };

    struct ImportPathParsingResult {
        ImportPathItem item;
    };

    struct ImportPathListParsingResult {
        std::vector<ImportPathItem> items;
    };

    struct ImportPathItemParsingResult {
        ImportPathItem item;
    };

    struct LetPrimaryParsingResult {
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<TypeAnnotationNode> type; // nullptr if no type annotation
    };

    struct ConstPrimaryParsingResult {
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<TypeAnnotationNode> type; // nullptr if no type annotation
    };

    struct AdditiveExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ArgumentListParsingResult {
        std::vector<std::unique_ptr<ExpressionNode>> arguments;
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

    struct BreakStatementParsingResult {
        std::unique_ptr<BreakStatementNode> statement;
    };

    struct StructBodyParsingResult {
        std::vector<std::unique_ptr<ValueDeclarationNode>> instanceProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> constructors;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

        std::vector<std::unique_ptr<ValueDeclarationNode>> staticProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;
    };

    struct StructMemberParsingResult {
        std::unique_ptr<DeclarationNode> declaration;
    };

    struct ClassBodyParsingResult {
        std::vector<std::unique_ptr<ValueDeclarationNode>> instanceProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> constructors;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

        std::vector<std::unique_ptr<ValueDeclarationNode>> staticProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;
    };

    struct ClassMemberParsingResult {
        std::unique_ptr<DeclarationNode> declaration;
    };

    struct ConditionalExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ConstructorParsingResult {
        std::unique_ptr<FunctionDeclarationNode> declaration;
    };

    struct ContinueStatementParsingResult {
        std::unique_ptr<ContinueStatementNode> statement;
    };

    struct ControlFlowStatementParsingResult {
        std::unique_ptr<ControlFlowStatementNode> statement;
    };

    struct CommandStatementParsingResult {
        std::unique_ptr<CommandStatementNode> statement;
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
        std::vector<std::unique_ptr<EnumMemberDeclarationNode>> members;

        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

        std::vector<std::unique_ptr<ValueDeclarationNode>> staticProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;
    };

    struct EnumItemParsingResult {
        std::unique_ptr<DeclarationNode> declaration;
    };

    struct EnumMemberParsingResult {
        std::unique_ptr<EnumMemberDeclarationNode> declaration;
    };

    struct NonEnumMemberItemParsingResult {
        std::unique_ptr<DeclarationNode> declaration;
    };

    struct EnumPropertyParsingResult {
        std::unique_ptr<ValueDeclarationNode> declaration;
    };

    struct OpaqueBodyParsingResult {
        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;
    };

    struct OpaqueMemberParsingResult {
        std::unique_ptr<FunctionDeclarationNode> declaration;
    };

    struct EqualityExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct InstanceofExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ExponentialExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ForStatementParsingResult {
        std::unique_ptr<ForStatementNode> statement;
    };

    struct FunctionBodyParsingResult {
        std::unique_ptr<BlockStatementNode> body;
    };

    struct FunctionHeaderParsingResult {
        std::unique_ptr<IdentifierNode> name;
        std::vector<GenericParameterItem> genericParameters;
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;
        std::unique_ptr<TypeAnnotationNode> returnType; // nullptr if the return type is omitted
    };

    struct GenericParameterListParsingResult {
        std::vector<GenericParameterItem> parameters;
    };

    struct GenericParameterParsingResult {
        GenericParameterItem parameter;
    };

    struct IfStatementParsingResult {
        std::unique_ptr<IfStatementNode> statement;
    };

    struct InterfaceBodyParsingResult {
        std::vector<std::unique_ptr<FunctionDeclarationNode>> methods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;
    };

    struct InterfaceMemberParsingResult {
        std::unique_ptr<FunctionDeclarationNode> declaration;
    };

    struct InterpolationParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct ListLiteralParsingResult {
        std::unique_ptr<ListLiteralExpressionNode> expression;
    };

    struct LiteralParsingResult {
        std::unique_ptr<LiteralExpressionNode> expression;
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

    struct MetadataItemListParsingResult {
        std::vector<MetadataItem> metadataItems;
    };

    struct MetadataItemParsingResult {
        MetadataItem metadataItem;
    };

    struct MetadataItemValueListParsingResult {
        std::vector<std::unique_ptr<LiteralExpressionNode>> values;
    };

    struct MultiplicativeExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct NullishCoalescingExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct OperatorParsingResult {
        std::unique_ptr<FunctionDeclarationNode> declaration;
    };

    struct OperatorHeaderParsingResult {
        std::unique_ptr<IdentifierNode> name;
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;
        std::unique_ptr<TypeAnnotationNode> returnType; // nullptr if the return type is omitted
    };

    struct ParameterExpressionParsingResult {
        std::unique_ptr<IdentifierNode> name;
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;
    };

    struct UnaryParameterExpressionParsingResult {
        std::unique_ptr<IdentifierNode> name;
    };

    struct BinaryParameterExpressionParsingResult {
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<ValueDeclarationNode> parameter;
    };

    struct FunctionCallParameterExpressionParsingResult {
        std::unique_ptr<IdentifierNode> name;
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;
    };

    struct SubscriptParameterExpressionParsingResult {
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<ValueDeclarationNode> indexParameter;
        std::unique_ptr<ValueDeclarationNode> valueParameter; // nullptr if not in the assignment form
    };

    struct ConversionParameterExpressionParsingResult {
        std::unique_ptr<IdentifierNode> name;
    };

    struct OperatorParameterParsingResult {
        std::unique_ptr<ValueDeclarationNode> declaration;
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

    struct IdentifierExpressionParsingResult {
        std::unique_ptr<IdentifierExpressionNode> expression;
    };

    struct MemberAccessPostfixParsingResult {
        std::unique_ptr<PrimaryExpressionNode> expression;
    };

    struct OptionalChainPostfixParsingResult {
        std::unique_ptr<PrimaryExpressionNode> expression;
    };

    struct FunctionCallPostfixParsingResult {
        std::vector<std::unique_ptr<ExpressionNode>> arguments;
    };

    struct SubscriptPostfixParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct GenericExpressionParsingResult {
        std::unique_ptr<PrimaryExpressionNode> expression;
    };

    struct StructPropertyParsingResult {
        std::unique_ptr<ValueDeclarationNode> declaration;
    };

    struct ClassPropertyParsingResult {
        std::unique_ptr<ValueDeclarationNode> declaration;
    };

    struct MethodParsingResult {
        std::unique_ptr<FunctionDeclarationNode> declaration;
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
        SelectorArgumentItem argument;
    };

    struct SelectorParsingResult {
        std::unique_ptr<SelectorLiteralExpressionNode> expression;
    };

    struct ShiftExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct StatementParsingResult {
        std::unique_ptr<StatementNode> statement;
    };

    struct StringParsingResult {
        std::unique_ptr<StringLiteralExpressionNode> expression;
    };

    struct SwitchStatementParsingResult {
        std::unique_ptr<SwitchStatementNode> statement;
    };

    struct ExpressionMatchParsingResult {
        std::unique_ptr<ExpressionNode> conditionExpression;
        std::vector<ExpressionMatchItem> items;
        std::unique_ptr<StatementNode> defaultCaseBody; // nullptr if no default case
    };

    struct TypeMatchParsingResult {
        std::unique_ptr<ValueDeclarationNode> conditionDeclaration;
        std::vector<TypeMatchItem> items;
        std::unique_ptr<StatementNode> defaultCaseBody; // nullptr if no default case
    };

    struct ExpressionCaseParsingResult {
        ExpressionMatchItem item;
    };

    struct TypeCaseParsingResult {
        TypeMatchItem item;
    };

    struct DefaultCaseParsingResult {
        std::unique_ptr<StatementNode> body;
    };

    struct TypeListParsingResult {
        bool commaSeparated;
        std::vector<std::unique_ptr<TypeAnnotationNode>> types;
    };

    struct TypeParsingResult {
        std::unique_ptr<TypeAnnotationNode> type;
    };

    struct FunctionTypeParsingResult {
        std::unique_ptr<FunctionTypeAnnotationNode> type;
    };

    struct NonFunctionTypeParsingResult {
        std::unique_ptr<TypeAnnotationNode> type;
    };

    struct UnwrappedTypeParsingResult {
        std::unique_ptr<TypeAnnotationNode> type;
    };

    struct PrimitiveTypeParsingResult {
        PrimitiveTypeKind typeKind;
    };

    struct CustomizedTypeParsingResult {
        std::unique_ptr<CustomizedTypeAnnotationNode> type;
    };

    struct UnaryExpressionParsingResult {
        std::unique_ptr<ExpressionNode> expression;
    };

    struct VariableDeclarationStatementParsingResult {
        std::unique_ptr<ValueDeclarationStatementNode> statement;
    };

    struct ConstantDeclarationStatementParsingResult {
        std::unique_ptr<ValueDeclarationStatementNode> statement;
    };

    struct UnlessStatementParsingResult {
        std::unique_ptr<UnlessStatementNode> statement;
    };

    struct WhileStatementParsingResult {
        std::unique_ptr<WhileStatementNode> statement;
    };

    struct DoWhileStatementParsingResult {
        std::unique_ptr<DoWhileStatementNode> statement;
    };
} // namespace vnlc
