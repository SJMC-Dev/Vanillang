#pragma once

#include "Results.hpp"
#include "ast/ModuleNode.hpp"
#include "common/Diagnostic.hpp"
#include "common/SourceLocation.hpp"
#include "parser/Contexts.hpp"
#include "parser/Results.hpp"
#include "token/Token.hpp"
#include <functional>
#include <memory>
#include <stdexcept>
#include <unordered_set>
#include <vector>

namespace vnlc {
    class ParseResult {
    private:
        std::unique_ptr<ModuleNode> moduleNode;
        std::vector<Diagnostic> errors;

    public:
        ParseResult(std::unique_ptr<ModuleNode>&& moduleNode, std::vector<Diagnostic>&& errors) noexcept;

        ParseResult(const ParseResult&) = delete;
        ParseResult& operator=(const ParseResult&) = delete;
        ParseResult(ParseResult&&) noexcept = default;
        ParseResult& operator=(ParseResult&&) noexcept = default;

        [[nodiscard]] const ModuleNode& getModuleNode() const noexcept;
        [[nodiscard]] const std::vector<Diagnostic>& getErrors() const noexcept;
    };

    struct SyntaxError : public std::runtime_error {
    public:
        SourceLocation location;

        SyntaxError(std::string_view message, const SourceLocation& location);
    };

    class Parser {
    private:
        std::reference_wrapper<const std::vector<Token>> tokens;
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
        [[nodiscard]] bool checkAny(const std::unordered_set<TokenKind>& expectedKinds) const noexcept;
        [[nodiscard]] bool endsWithNewlineOrEof() const noexcept;
        [[nodiscard]] bool stmtEnd() const noexcept;

        bool match(TokenKind expectedKind) noexcept;
        bool matchAny(const std::unordered_set<TokenKind>& expectedKinds) noexcept;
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
        [[nodiscard]] ReturnTypeParsingResult parseReturnType();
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
        [[nodiscard]] OperatorParameterParsingResult parseOperatorParameter();

        // expr
        [[nodiscard]] ExpressionParsingResult parseExpression();
        [[nodiscard]] ConditionalExpressionParsingResult parseConditionalExpression();
        [[nodiscard]] NullishCoalescingExpressionParsingResult parseNullishCoalescingExpression();
        [[nodiscard]] LogicalOrExpressionParsingResult parseLogicalOrExpression();
        [[nodiscard]] LogicalAndExpressionParsingResult parseLogicalAndExpression();
        [[nodiscard]] EqualityExpressionParsingResult parseEqualityExpression();
        [[nodiscard]] InstanceofExpressionParsingResult parseInstanceofExpression();
        [[nodiscard]] RelationalExpressionParsingResult parseRelationalExpression();
        [[nodiscard]] RangeExpressionParsingResult parseRangeExpression();
        [[nodiscard]] BitwiseOrExpressionParsingResult parseBitwiseOrExpression();
        [[nodiscard]] BitwiseXorExpressionParsingResult parseBitwiseXorExpression();
        [[nodiscard]] BitwiseAndExpressionParsingResult parseBitwiseAndExpression();
        [[nodiscard]] ShiftExpressionParsingResult parseShiftExpression();
        [[nodiscard]] AdditiveExpressionParsingResult parseAdditiveExpression();
        [[nodiscard]] MultiplicativeExpressionParsingResult parseMultiplicativeExpression();
        [[nodiscard]] UnaryExpressionParsingResult parseUnaryExpression();
        [[nodiscard]] ExponentialExpressionParsingResult parseExponentialExpression();
        [[nodiscard]] PostfixExpressionParsingResult parsePostfixExpression();
        [[nodiscard]] PrimaryExpressionParsingResult parsePrimaryExpression();
        [[nodiscard]] GenericExpressionParsingResult parseGenericExpression();
        [[nodiscard]] IdentifierExpressionParsingResult parseIdentifierExpression();
        [[nodiscard]] MemberAccessPostfixParsingResult parseMemberAccessPostfix();
        [[nodiscard]] OptionalChainPostfixParsingResult parseOptionalChainPostfix();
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
        [[nodiscard]] StatementParsingResult parseStatement();
        [[nodiscard]] VariableDeclarationStatementParsingResult parseVariableDeclarationStatement();
        [[nodiscard]] ConstantDeclarationStatementParsingResult parseConstantDeclarationStatement();
        [[nodiscard]] BlockStatementParsingResult parseBlockStatement();
        [[nodiscard]] ControlFlowStatementParsingResult parseControlFlowStatement();
        [[nodiscard]] CommandStatementParsingResult parseCommandStatement();
        [[nodiscard]] IfStatementParsingResult parseIfStatement();
        [[nodiscard]] SwitchStatementParsingResult parseSwitchStatement();
        [[nodiscard]] WhileStatementParsingResult parseWhileStatement(WhileStatementParsingContext context);
        [[nodiscard]] ForStatementParsingResult parseForStatement(ForStatementParsingContext context);
        [[nodiscard]] ReturnStatementParsingResult parseReturnStatement();
        [[nodiscard]] BreakStatementParsingResult parseBreakStatement();
        [[nodiscard]] ContinueStatementParsingResult parseContinueStatement();
        [[nodiscard]] ReloadStatementParsingResult parseReloadStatement();
        [[nodiscard]] ExpressionMatchParsingResult parseExpressionMatch();
        [[nodiscard]] TypeMatchParsingResult parseTypeMatch();
        [[nodiscard]] ExpressionCaseParsingResult parseExpressionCase();
        [[nodiscard]] TypeCaseParsingResult parseTypeCase();
        [[nodiscard]] DefaultCaseParsingResult parseDefaultCase();

    public:
        explicit Parser(const std::vector<Token>& tokens, std::string_view moduleName, std::string_view moduleQualifiedName);

        [[nodiscard]] ParseResult parse();
    };
} // namespace vnlc
