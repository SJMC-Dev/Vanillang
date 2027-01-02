#pragma once

#include "Results.hpp"
#include "ast/ModuleNode.hpp"
#include "common/Diagnostic.hpp"
#include "common/SourceLocation.hpp"
#include "parser/Contexts.hpp"
#include "parser/Results.hpp"
#include "token/Token.hpp"
#include <memory>
#include <span>
#include <vector>

namespace vnlc {
    class ModuleParserResult {
    private:
        std::unique_ptr<ModuleNode> moduleNode;
        std::vector<Diagnostic> errors;

    public:
        ModuleParserResult(std::unique_ptr<ModuleNode>&& moduleNode, std::vector<Diagnostic>&& errors) noexcept;

        ModuleParserResult(const ModuleParserResult&) = delete;
        ModuleParserResult& operator=(const ModuleParserResult&) = delete;
        ModuleParserResult(ModuleParserResult&&) noexcept = default;
        ModuleParserResult& operator=(ModuleParserResult&&) noexcept = default;

        [[nodiscard]] std::unique_ptr<ModuleNode> takeModuleNode() noexcept;
        [[nodiscard]] std::vector<Diagnostic> takeErrors() noexcept;
    };

    class ModuleParser {
    private:
        std::span<Token> tokens;
        std::string_view moduleName;
        std::string_view moduleQualifiedName;
        std::size_t offset = 0;
        std::size_t consumedRightAngles = 0;

        [[nodiscard]] const Token& peek(std::size_t index = 0) const noexcept;
        [[nodiscard]] SourceLocation locate() const noexcept;
        [[nodiscard]] bool hasNextToken() const noexcept;
        void advance() noexcept;
        void restore(std::size_t index) noexcept;

        [[nodiscard]] bool check(TokenKind expectedKind) const noexcept;
        [[nodiscard]] bool checkGeneralizedIdentifier() const noexcept;
        [[nodiscard]] bool checkAny(std::span<const TokenKind> expectedKinds) const noexcept;
        [[nodiscard]] bool endsWithNewlineOrEof() const noexcept;
        [[nodiscard]] bool stmtEnd(StatementParsingContext context) const noexcept;

        bool match(TokenKind expectedKind) noexcept;
        bool matchAny(std::span<const TokenKind> expectedKinds) noexcept;
        bool consumeRightAngle() noexcept;
        bool consumeEqual() noexcept;

        [[nodiscard]] std::unique_ptr<IdentifierNode> constructCurrentIdentifierNode() noexcept;

        // module
        [[nodiscard]] ModuleParsingResult parseModule();

        // metadata
        [[nodiscard]] MetadataParsingResult parseMetadata();
        [[nodiscard]] MetadataItemListParsingResult parseMetadataItemList();
        [[nodiscard]] MetadataItemParsingResult parseMetadataItem();
        [[nodiscard]] MetadataItemValueListParsingResult parseMetadataItemValueList();

        // type
        [[nodiscard]] TypeListParsingResult parseTypeList();
        [[nodiscard]] TypeParsingResult parseType();
        [[nodiscard]] FunctionTypeParsingResult parseFunctionType();
        [[nodiscard]] NonFunctionTypeParsingResult parseNonFunctionType();
        [[nodiscard]] UnwrappedTypeParsingResult parseUnwrappedType();
        [[nodiscard]] PrimitiveTypeParsingResult parsePrimitiveType();
        [[nodiscard]] CustomizedTypeParsingResult parseCustomizedType();

        // generic
        [[nodiscard]] GenericParameterListParsingResult parseGenericParameterList();
        [[nodiscard]] GenericParameterParsingResult parseGenericParameter();

        // decl
        [[nodiscard]] ImportDeclarationParsingResult parseImportDeclaration();
        [[nodiscard]] ImportPathParsingResult parseImportPath();
        [[nodiscard]] ImportPathListParsingResult parseImportPathList();
        [[nodiscard]] ImportPathItemParsingResult parseImportPathItem();
        [[nodiscard]] TopIdentifierDeclarationParsingResult parseTopIdentifierDeclaration();
        [[nodiscard]] VariableDeclarationParsingResult parseVariableDeclaration(VariableDeclarationParsingContext context);
        [[nodiscard]] ConstantDeclarationParsingResult parseConstantDeclaration(ConstantDeclarationParsingContext context);
        [[nodiscard]] FunctionDeclarationParsingResult parseFunctionDeclaration(FunctionDeclarationParsingContext context);
        [[nodiscard]] TypeDeclarationParsingResult parseTypeDeclaration(TypeDeclarationParsingContext context);
        [[nodiscard]] StructDeclarationParsingResult parseStructDeclaration(StructDeclarationParsingContext context);
        [[nodiscard]] ClassDeclarationParsingResult parseClassDeclaration(ClassDeclarationParsingContext context);
        [[nodiscard]] InterfaceDeclarationParsingResult parseInterfaceDeclaration(InterfaceDeclarationParsingContext context);
        [[nodiscard]] EnumDeclarationParsingResult parseEnumDeclaration(EnumDeclarationParsingContext context);
        [[nodiscard]] OpaqueDeclarationParsingResult parseOpaqueDeclaration(OpaqueDeclarationParsingContext context);
        [[nodiscard]] TypeAliasDeclarationParsingResult parseTypeAliasDeclaration(TypeAliasDeclarationParsingContext context);
        [[nodiscard]] LetPrimaryParsingResult parseLetPrimary();
        [[nodiscard]] ConstPrimaryParsingResult parseConstPrimary();
        [[nodiscard]] FunctionHeaderParsingResult parseFunctionHeader();
        [[nodiscard]] FunctionBodyParsingResult parseFunctionBody();
        [[nodiscard]] ParameterListParsingResult parseParameterList();
        [[nodiscard]] ParameterParsingResult parseParameter();
        [[nodiscard]] StructBodyParsingResult parseStructBody();
        [[nodiscard]] StructMemberParsingResult parseStructMember();
        [[nodiscard]] ClassBodyParsingResult parseClassBody();
        [[nodiscard]] ClassMemberParsingResult parseClassMember();
        [[nodiscard]] StructPropertyParsingResult parseStructProperty(StructPropertyParsingContext context);
        [[nodiscard]] ClassPropertyParsingResult parseClassProperty(ClassPropertyParsingContext context);
        [[nodiscard]] MethodParsingResult parseMethod(MethodParsingContext context);
        [[nodiscard]] ConstructorParsingResult parseConstructor(ConstructorParsingContext context);
        [[nodiscard]] OperatorParsingResult parseOperator(OperatorParsingContext context);
        [[nodiscard]] OperatorHeaderParsingResult parseOperatorHeader();
        [[nodiscard]] InterfaceBodyParsingResult parseInterfaceBody();
        [[nodiscard]] InterfaceMemberParsingResult parseInterfaceMember();
        [[nodiscard]] EnumBodyParsingResult parseEnumBody();
        [[nodiscard]] EnumItemParsingResult parseEnumItem();
        [[nodiscard]] EnumMemberParsingResult parseEnumMember(EnumMemberParsingContext context);
        [[nodiscard]] NonEnumMemberItemParsingResult parseNonEnumMemberItem(NonEnumMemberItemParsingContext context);
        [[nodiscard]] EnumAssociatedValueListParsingResult parseEnumAssociatedValueList();
        [[nodiscard]] EnumAssociatedValueParsingResult parseEnumAssociatedValue();
        [[nodiscard]] EnumPropertyParsingResult parseEnumProperty(EnumPropertyParsingContext context);
        [[nodiscard]] OpaqueBodyParsingResult parseOpaqueBody();
        [[nodiscard]] OpaqueMemberParsingResult parseOpaqueMember();
        [[nodiscard]] ParameterExpressionParsingResult parseParameterExpression();
        [[nodiscard]] UnaryParameterExpressionParsingResult parseUnaryParameterExpression();
        [[nodiscard]] BinaryParameterExpressionParsingResult parseBinaryParameterExpression();
        [[nodiscard]] FunctionCallParameterExpressionParsingResult parseFunctionCallParameterExpression();
        [[nodiscard]] SubscriptParameterExpressionParsingResult parseSubscriptParameterExpression();
        [[nodiscard]] ConversionParameterExpressionParsingResult parseConversionParameterExpression();
        [[nodiscard]] OperatorParameterParsingResult parseOperatorParameter();

        // expr
        [[nodiscard]] ExpressionParsingResult parseExpression(ExpressionParsingContext context = {});
        [[nodiscard]] ConditionalExpressionParsingResult parseConditionalExpression(ExpressionParsingContext context);
        [[nodiscard]] NullishCoalescingExpressionParsingResult parseNullishCoalescingExpression(ExpressionParsingContext context);
        [[nodiscard]] LogicalOrExpressionParsingResult parseLogicalOrExpression(ExpressionParsingContext context);
        [[nodiscard]] LogicalAndExpressionParsingResult parseLogicalAndExpression(ExpressionParsingContext context);
        [[nodiscard]] BitwiseOrExpressionParsingResult parseBitwiseOrExpression(ExpressionParsingContext context);
        [[nodiscard]] BitwiseXorExpressionParsingResult parseBitwiseXorExpression(ExpressionParsingContext context);
        [[nodiscard]] BitwiseAndExpressionParsingResult parseBitwiseAndExpression(ExpressionParsingContext context);
        [[nodiscard]] EqualityExpressionParsingResult parseEqualityExpression(ExpressionParsingContext context);
        [[nodiscard]] InstanceofExpressionParsingResult parseInstanceofExpression(ExpressionParsingContext context);
        [[nodiscard]] RelationalExpressionParsingResult parseRelationalExpression(ExpressionParsingContext context);
        [[nodiscard]] RangeExpressionParsingResult parseRangeExpression(ExpressionParsingContext context);
        [[nodiscard]] ShiftExpressionParsingResult parseShiftExpression(ExpressionParsingContext context);
        [[nodiscard]] AdditiveExpressionParsingResult parseAdditiveExpression(ExpressionParsingContext context);
        [[nodiscard]] MultiplicativeExpressionParsingResult parseMultiplicativeExpression(ExpressionParsingContext context);
        [[nodiscard]] UnaryExpressionParsingResult parseUnaryExpression(ExpressionParsingContext context);
        [[nodiscard]] ExponentialExpressionParsingResult parseExponentialExpression(ExpressionParsingContext context);
        [[nodiscard]] PostfixExpressionParsingResult parsePostfixExpression(ExpressionParsingContext context);
        [[nodiscard]] PrimaryExpressionParsingResult parsePrimaryExpression(ExpressionParsingContext context);
        [[nodiscard]] GenericExpressionParsingResult parseGenericExpression(ExpressionParsingContext context);
        [[nodiscard]] IdentifierExpressionParsingResult parseIdentifierExpression();
        [[nodiscard]] MemberAccessPostfixParsingResult parseMemberAccessPostfix(ExpressionParsingContext context);
        [[nodiscard]] OptionalChainPostfixParsingResult parseOptionalChainPostfix(ExpressionParsingContext context);
        [[nodiscard]] FunctionCallPostfixParsingResult parseFunctionCallPostfix();
        [[nodiscard]] SubscriptPostfixParsingResult parseSubscriptPostfix();
        [[nodiscard]] ArgumentListParsingResult parseArgumentList();

        // literal
        [[nodiscard]] LiteralParsingResult parseLiteral();
        [[nodiscard]] StringParsingResult parseString();
        [[nodiscard]] ListLiteralParsingResult parseListLiteral();
        [[nodiscard]] DictLiteralParsingResult parseDictLiteral();
        [[nodiscard]] SelectorParsingResult parseSelector();
        [[nodiscard]] InterpolationParsingResult parseInterpolation();
        [[nodiscard]] DictEntryParsingResult parseDictEntry();
        [[nodiscard]] SelectorArgumentListParsingResult parseSelectorArgumentList();
        [[nodiscard]] SelectorArgumentParsingResult parseSelectorArgument();

        // stmt
        [[nodiscard]] StatementParsingResult parseStatement(StatementParsingContext context = {});
        [[nodiscard]] VariableDeclarationStatementParsingResult parseVariableDeclarationStatement();
        [[nodiscard]] ConstantDeclarationStatementParsingResult parseConstantDeclarationStatement();
        [[nodiscard]] BlockStatementParsingResult parseBlockStatement();
        [[nodiscard]] ControlFlowStatementParsingResult parseControlFlowStatement(StatementParsingContext context);
        [[nodiscard]] CommandStatementParsingResult parseCommandStatement();
        [[nodiscard]] IfStatementParsingResult parseIfStatement(StatementParsingContext context);
        [[nodiscard]] UnlessStatementParsingResult parseUnlessStatement(StatementParsingContext context);
        [[nodiscard]] SwitchStatementParsingResult parseSwitchStatement();
        [[nodiscard]] WhileStatementParsingResult parseWhileStatement(WhileStatementParsingContext context);
        [[nodiscard]] DoWhileStatementParsingResult parseDoWhileStatement(DoWhileStatementParsingContext context);
        [[nodiscard]] ForStatementParsingResult parseForStatement(ForStatementParsingContext context);
        [[nodiscard]] ReturnStatementParsingResult parseReturnStatement(StatementParsingContext context);
        [[nodiscard]] BreakStatementParsingResult parseBreakStatement(StatementParsingContext context);
        [[nodiscard]] ContinueStatementParsingResult parseContinueStatement(StatementParsingContext context);
        [[nodiscard]] ReloadStatementParsingResult parseReloadStatement();
        [[nodiscard]] ExpressionMatchParsingResult parseExpressionMatch();
        [[nodiscard]] TypeMatchParsingResult parseTypeMatch();
        [[nodiscard]] ExpressionCaseParsingResult parseExpressionCase();
        [[nodiscard]] TypeCaseParsingResult parseTypeCase();
        [[nodiscard]] DefaultCaseParsingResult parseDefaultCase();

    public:
        explicit ModuleParser(std::span<Token> tokens, std::string_view moduleName, std::string_view moduleQualifiedName);

        [[nodiscard]] ModuleParserResult parse();
    };
} // namespace vnlc
