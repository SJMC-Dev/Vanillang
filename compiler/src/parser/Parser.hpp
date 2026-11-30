#pragma once

#include "ast/ModuleNode.hpp"
#include "config/Config.hpp"
#include "diagnostic/Diagnostic.hpp"
#include "parser/Context.hpp"
#include "parser/Result.hpp"
#include "token/Token.hpp"
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace vnlc {
    class Outline { // for collecting function and type names
    private:
        std::vector<std::string> names;
        std::unordered_map<std::string, Outline> children;

    public:
        Outline() = delete;

        Outline(std::vector<std::string>&& names, std::unordered_map<std::string, Outline>&& children);

        [[nodiscard]] bool hasName(const std::string& name) const noexcept;
        [[nodiscard]] const Outline& getChildByName(const std::string& name) const noexcept;
    };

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

    class Parser {
    private:
        std::reference_wrapper<std::vector<Token>> tokens;
        std::size_t offset = 0;
        bool endsWithNewlineOrEof = false;

        Outline localOutline;
        std::unordered_map<std::string, Outline> importedNameBindings;

        [[nodiscard]] const Token& peek() const;
        [[nodiscard]] bool hasNextToken() const noexcept;
        void advance();
        void reset();

        [[nodiscard]] bool check(TokenKind expectedKind);
        [[nodiscard]] bool checkGeneralizedIdentifier();
        [[nodiscard]] bool checkAny(const std::unordered_set<TokenKind>& expectedKinds);
        [[nodiscard]] bool match(TokenKind expectedKind);
        [[nodiscard]] bool matchAny(const std::unordered_set<TokenKind>& expectedKinds);
        [[nodiscard]] bool consumeRightAngleInType();

        [[nodiscard]] std::unique_ptr<IdentifierNode> constructCurrentIdentifierNode();

        [[nodiscard]] ModuleParsingResult parseModule(ModuleParsingContext context);

        [[nodiscard]] ImportDeclarationParsingResult parseImportDeclaration();
        [[nodiscard]] TopIdentifierDeclarationParsingResult parseTopIdentifierDeclaration();
        [[nodiscard]] VariableDeclarationParsingResult parseVariableDeclaration(VariableDeclarationParsingContext context);
        [[nodiscard]] ConstantDeclarationParsingResult parseConstantDeclaration(ConstantDeclarationParsingContext context);
        [[nodiscard]] FunctionDeclarationParsingResult parseFunctionDeclaration(FunctionDeclarationParsingContext context);
        [[nodiscard]] TypeDeclarationParsingResult parseTypeDeclaration(TypeDeclarationParsingContext context);
        [[nodiscard]] ClassDeclarationParsingResult parseClassDeclaration(ClassDeclarationParsingContext context);
        [[nodiscard]] InterfaceDeclarationParsingResult parseInterfaceDeclaration(InterfaceDeclarationParsingContext context);
        [[nodiscard]] EnumDeclarationParsingResult parseEnumDeclaration(EnumDeclarationParsingContext context);
        [[nodiscard]] OpaqueDeclarationParsingResult parseOpaqueDeclaration(OpaqueDeclarationParsingContext context);
        [[nodiscard]] TypeAliasDeclarationParsingResult parseTypeAliasDeclaration(TypeAliasDeclarationParsingContext context);

        [[nodiscard]] PropertyParsingResult parseProperty(PropertyParsingContext context);
        [[nodiscard]] InterfaceMemberParsingResult parseInterfaceMember();
        [[nodiscard]] MetadataParsingResult parseMetadata();
        [[nodiscard]] LetPrimaryParsingResult parseLetPrimary(LetPrimaryParsingContext context);
        [[nodiscard]] OperatorDeclarationParsingResult parseOperatorDeclaration(OperatorDeclarationParsingContext context);
        [[nodiscard]] ParameterListParsingResult parseParameterList();

        [[nodiscard]] ImportPathParsingResult parseImportPath();
        [[nodiscard]] MetadataTermParsingResult parseMetadataTerm();
        [[nodiscard]] FunctionHeaderParsingResult parseFunctionHeader();
        [[nodiscard]] TypeParsingResult parseType();
        [[nodiscard]] ParameterParsingResult parseParameter();
        [[nodiscard]] GenericParameterListParsingResult parseGenericParameterList();
        [[nodiscard]] GenericArgumentListParsingResult parseGenericArgumentList();
        [[nodiscard]] ImportPathListParsingResult parseImportPathList();
        [[nodiscard]] FunctionBodyParsingResult parseFunctionBody();
        [[nodiscard]] ClassBodyParsingResult parseClassBody();
        [[nodiscard]] InterfaceBodyParsingResult parseInterfaceBody();
        [[nodiscard]] EnumBodyParsingResult parseEnumBody();
        [[nodiscard]] ImportPathItemParsingResult parseImportPathItem();
        [[nodiscard]] ClassMemberParsingResult parseClassMember();
        [[nodiscard]] ConstructorParsingResult parseConstructor(ConstructorParsingContext context);
        [[nodiscard]] EnumMemberParsingResult parseEnumMember();
        [[nodiscard]] EnumAssociatedValueListParsingResult parseEnumAssociatedValueList();
        [[nodiscard]] EnumAssociatedValueParsingResult parseEnumAssociatedValue();
        [[nodiscard]] ExpressionParsingResult parseExpression();

        [[nodiscard]] ConditionalExpressionParsingResult parseConditionalExpression();
        [[nodiscard]] NullishCoalescingExpressionParsingResult parseNullishCoalescingExpression();
        [[nodiscard]] LogicalOrExpressionParsingResult parseLogicalOrExpression();
        [[nodiscard]] LogicalAndExpressionParsingResult parseLogicalAndExpression();
        [[nodiscard]] EqualityExpressionParsingResult parseEqualityExpression();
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
        [[nodiscard]] IdentifierLikeParsingResult parseIdentifierLike(IdentifierLikeParsingContext context);
        [[nodiscard]] PrimaryExpressionParsingResult parsePrimaryExpression();
        [[nodiscard]] LiteralParsingResult parseLiteral();
        [[nodiscard]] StringParsingResult parseString();
        [[nodiscard]] BooleanParsingResult parseBoolean();
        [[nodiscard]] ListLikeLiteralParsingResult parseListLikeLiteral();
        [[nodiscard]] DictLiteralParsingResult parseDictLiteral();
        [[nodiscard]] SelectorParsingResult parseSelector();
        [[nodiscard]] ArgumentListParsingResult parseArgumentList();
        [[nodiscard]] InterpolationParsingResult parseInterpolation();
        [[nodiscard]] DictEntryParsingResult parseDictEntry();
        [[nodiscard]] SelectorArgumentListParsingResult parseSelectorArgumentList();
        [[nodiscard]] SelectorArgumentParsingResult parseSelectorArgument();
        [[nodiscard]] StatementParsingResult parseStatement();
        [[nodiscard]] AssignmentStatementParsingResult parseAssignmentStatement();
        [[nodiscard]] ExpressionStatementParsingResult parseExpressionStatement();
        [[nodiscard]] VariableDeclarationStatementParsingResult parseVariableDeclarationStatement();
        [[nodiscard]] BlockStatementParsingResult parseBlockStatement();
        [[nodiscard]] ControlFlowStatementParsingResult parseControlFlowStatement();
        [[nodiscard]] IfStatementParsingResult parseIfStatement();
        [[nodiscard]] SwitchStatementParsingResult parseSwitchStatement();
        [[nodiscard]] WhileStatementParsingResult parseWhileStatement(WhileStatementParsingContext context);
        [[nodiscard]] ForStatementParsingResult parseForStatement(ForStatementParsingContext context);
        [[nodiscard]] ReturnStatementParsingResult parseReturnStatement();
        [[nodiscard]] BreakStatementParsingResult parseBreakStatement();
        [[nodiscard]] ContinueStatementParsingResult parseContinueStatement();
        [[nodiscard]] ReloadStatementParsingResult parseReloadStatement();
        [[nodiscard]] SwitchCaseParsingResult parseSwitchCase();

    public:
        explicit Parser(std::vector<Token>& tokens);

        [[nodiscard]] ParseResult parse(const Config& config);
    };
} // namespace vnlc
