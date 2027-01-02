#include "ModuleParser.hpp"
#include "Contexts.hpp"
#include "Results.hpp"
#include "ast/AstItem.hpp"
#include "ast/AstNode.hpp"
#include "ast/DeclarationNode.hpp"
#include "ast/ExpressionNode.hpp"
#include "ast/IdentifierNode.hpp"
#include "ast/ModuleNode.hpp"
#include "ast/StatementNode.hpp"
#include "ast/TypeAnnotationNode.hpp"
#include "common/Diagnostic.hpp"
#include "common/Enums.hpp"
#include "common/Errors.hpp"
#include "common/SourceLocation.hpp"
#include "token/Token.hpp"
#include <algorithm>
#include <array>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace vnlc {
    namespace {
        constexpr std::array primitiveTypes = {
            TokenKind::INT_TYPE,    TokenKind::LONG_TYPE, TokenKind::FLOAT_TYPE, TokenKind::DOUBLE_TYPE, TokenKind::BOOL_TYPE,
            TokenKind::STRING_TYPE, TokenKind::LIST_TYPE, TokenKind::DICT_TYPE,  TokenKind::VOID_TYPE,
        };

        constexpr auto primitiveTypeKindMap = std::to_array<std::pair<TokenKind, PrimitiveTypeKind>>({
            { TokenKind::INT_TYPE, PrimitiveTypeKind::INT },
            { TokenKind::LONG_TYPE, PrimitiveTypeKind::LONG },
            { TokenKind::FLOAT_TYPE, PrimitiveTypeKind::FLOAT },
            { TokenKind::DOUBLE_TYPE, PrimitiveTypeKind::DOUBLE },
            { TokenKind::BOOL_TYPE, PrimitiveTypeKind::BOOLEAN },
            { TokenKind::STRING_TYPE, PrimitiveTypeKind::STRING },
            { TokenKind::LIST_TYPE, PrimitiveTypeKind::LIST },
            { TokenKind::DICT_TYPE, PrimitiveTypeKind::DICT },
            { TokenKind::VOID_TYPE, PrimitiveTypeKind::VOID },
        });

        constexpr std::array rightAnglesWithoutEqual = {
            TokenKind::RIGHT_ANGLE,
            TokenKind::DOUBLE_RIGHT_ANGLE,
            TokenKind::TRIPLE_RIGHT_ANGLE,
        };

        constexpr std::array rightAnglesWithEqual = {
            TokenKind::RIGHT_ANGLE_EQUAL,
            TokenKind::DOUBLE_RIGHT_ANGLE_EQUAL,
            TokenKind::TRIPLE_RIGHT_ANGLE_EQUAL,
        };

        constexpr std::array typeDeclStarters = {
            TokenKind::STRUCT, TokenKind::CLASS, TokenKind::FINAL, TokenKind::INTERFACE, TokenKind::ENUM, TokenKind::OPAQUE, TokenKind::TYPE,
        };

        constexpr std::array unaryParameterExpressionOperators = {
            TokenKind::PLUS,
            TokenKind::MINUS,
            TokenKind::TILDE,
        };

        constexpr auto unaryOverloadNames = std::to_array<std::pair<TokenKind, std::string_view>>({
            { TokenKind::PLUS, "uadd" },
            { TokenKind::MINUS, "usub" },
            { TokenKind::TILDE, "bnot" },
        });

        constexpr std::array reversibleBinaryOperators = {
            TokenKind::PLUS,    TokenKind::MINUS,           TokenKind::ASTERISK,  TokenKind::SLASH, TokenKind::DOUBLE_SLASH,
            TokenKind::PERCENT, TokenKind::DOUBLE_ASTERISK, TokenKind::AMPERSAND, TokenKind::PIPE,  TokenKind::CARET,
        };

        constexpr std::array nonReversibleBinaryOperators = {
            TokenKind::DOUBLE_EQUAL, TokenKind::LEFT_ANGLE_EQUAL_RIGHT_ANGLE, TokenKind::DOUBLE_LEFT_ANGLE, TokenKind::DOUBLE_RIGHT_ANGLE, TokenKind::TRIPLE_RIGHT_ANGLE, TokenKind::DOUBLE_DOT,
        };

        constexpr auto binaryOverloadNames = std::to_array<std::pair<TokenKind, std::string_view>>({
            { TokenKind::PLUS, "add" },
            { TokenKind::MINUS, "sub" },
            { TokenKind::ASTERISK, "mul" },
            { TokenKind::SLASH, "div" },
            { TokenKind::DOUBLE_SLASH, "idiv" },
            { TokenKind::PERCENT, "mod" },
            { TokenKind::DOUBLE_ASTERISK, "pow" },
            { TokenKind::DOUBLE_EQUAL, "eq" },
            { TokenKind::LEFT_ANGLE_EQUAL_RIGHT_ANGLE, "cmp" },
            { TokenKind::AMPERSAND, "band" },
            { TokenKind::PIPE, "bor" },
            { TokenKind::CARET, "bxor" },
            { TokenKind::DOUBLE_LEFT_ANGLE, "sla" },
            { TokenKind::DOUBLE_RIGHT_ANGLE, "sra" },
            { TokenKind::TRIPLE_RIGHT_ANGLE, "srl" },
            { TokenKind::DOUBLE_DOT, "rnge" },
        });

        constexpr auto reversedBinaryOverloadNames = std::to_array<std::pair<TokenKind, std::string_view>>({
            { TokenKind::PLUS, "radd" },
            { TokenKind::MINUS, "rsub" },
            { TokenKind::ASTERISK, "rmul" },
            { TokenKind::SLASH, "rdiv" },
            { TokenKind::DOUBLE_SLASH, "ridiv" },
            { TokenKind::PERCENT, "rmod" },
            { TokenKind::DOUBLE_ASTERISK, "rpow" },
            { TokenKind::AMPERSAND, "rband" },
            { TokenKind::PIPE, "rbor" },
            { TokenKind::CARET, "rbxor" },
        });

        constexpr std::array equalityOperators = {
            TokenKind::DOUBLE_EQUAL,
            TokenKind::TRIPLE_EQUAL,
            TokenKind::EXCLAMATION_EQUAL,
            TokenKind::EXCLAMATION_DOUBLE_EQUAL,
        };

        constexpr auto equalityExpressionKinds = std::to_array<std::pair<TokenKind, BinaryExpressionKind>>({
            { TokenKind::DOUBLE_EQUAL, BinaryExpressionKind::EQUAL },
            { TokenKind::TRIPLE_EQUAL, BinaryExpressionKind::REFERENCE_EQUAL },
            { TokenKind::EXCLAMATION_EQUAL, BinaryExpressionKind::NOT_EQUAL },
            { TokenKind::EXCLAMATION_DOUBLE_EQUAL, BinaryExpressionKind::REFERENCE_NOT_EQUAL },
        });

        constexpr std::array relationalOperators = {
            TokenKind::LEFT_ANGLE, TokenKind::LEFT_ANGLE_EQUAL, TokenKind::RIGHT_ANGLE, TokenKind::RIGHT_ANGLE_EQUAL, TokenKind::LEFT_ANGLE_EQUAL_RIGHT_ANGLE,
        };

        constexpr auto relationalExpressionKinds = std::to_array<std::pair<TokenKind, BinaryExpressionKind>>({
            { TokenKind::LEFT_ANGLE, BinaryExpressionKind::LESS_THAN },
            { TokenKind::LEFT_ANGLE_EQUAL, BinaryExpressionKind::LESS_THAN_OR_EQUAL },
            { TokenKind::RIGHT_ANGLE, BinaryExpressionKind::GREATER_THAN },
            { TokenKind::RIGHT_ANGLE_EQUAL, BinaryExpressionKind::GREATER_THAN_OR_EQUAL },
            { TokenKind::LEFT_ANGLE_EQUAL_RIGHT_ANGLE, BinaryExpressionKind::COMPARISON },
        });

        constexpr std::array expressionStarters = {
            TokenKind::IDENTIFIER,   TokenKind::NUMBER,          TokenKind::STRING,     TokenKind::TRUE_LITERAL, TokenKind::FALSE_LITERAL,
            TokenKind::THIS,         TokenKind::SUPER,           TokenKind::NONE,       TokenKind::CALLEE,       TokenKind::VERSION,
            TokenKind::INT_TYPE,     TokenKind::LONG_TYPE,       TokenKind::FLOAT_TYPE, TokenKind::DOUBLE_TYPE,  TokenKind::BOOL_TYPE,
            TokenKind::STRING_TYPE,  TokenKind::LIST_TYPE,       TokenKind::DICT_TYPE,  TokenKind::VOID_TYPE,    TokenKind::LEFT_PARENTHESIS,
            TokenKind::LEFT_BRACKET, TokenKind::LEFT_BRACE,      TokenKind::PLUS,       TokenKind::MINUS,        TokenKind::TILDE,
            TokenKind::EXCLAMATION,  TokenKind::SELECTOR_PREFIX,
        };

        constexpr std::array identifierFollowers = {
            TokenKind::DOT,
            TokenKind::QUESTION_DOT,
            TokenKind::LEFT_PARENTHESIS,
            TokenKind::LEFT_BRACKET,
            TokenKind::DOUBLE_ASTERISK,
            TokenKind::ASTERISK,
            TokenKind::SLASH,
            TokenKind::DOUBLE_SLASH,
            TokenKind::PERCENT,
            TokenKind::PLUS,
            TokenKind::MINUS,
            TokenKind::DOUBLE_LEFT_ANGLE,
            TokenKind::DOUBLE_RIGHT_ANGLE,
            TokenKind::TRIPLE_RIGHT_ANGLE,
            TokenKind::DOUBLE_DOT,
            TokenKind::LEFT_ANGLE,
            TokenKind::LEFT_ANGLE_EQUAL,
            TokenKind::RIGHT_ANGLE,
            TokenKind::RIGHT_ANGLE_EQUAL,
            TokenKind::LEFT_ANGLE_EQUAL_RIGHT_ANGLE,
            TokenKind::INSTANCEOF,
            TokenKind::DOUBLE_EQUAL,
            TokenKind::TRIPLE_EQUAL,
            TokenKind::EXCLAMATION_EQUAL,
            TokenKind::EXCLAMATION_DOUBLE_EQUAL,
            TokenKind::AMPERSAND,
            TokenKind::CARET,
            TokenKind::PIPE,
            TokenKind::DOUBLE_AMPERSAND,
            TokenKind::DOUBLE_PIPE,
            TokenKind::DOUBLE_QUESTION,
            TokenKind::QUESTION,
            TokenKind::COLON,
            TokenKind::COMMA,
            TokenKind::RIGHT_PARENTHESIS,
            TokenKind::RIGHT_BRACKET,
            TokenKind::RIGHT_BRACE,
        };

        constexpr std::array shiftOperators = {
            TokenKind::DOUBLE_LEFT_ANGLE,
            TokenKind::DOUBLE_RIGHT_ANGLE,
            TokenKind::TRIPLE_RIGHT_ANGLE,
        };

        constexpr auto shiftExpressionKinds = std::to_array<std::pair<TokenKind, BinaryExpressionKind>>({
            { TokenKind::DOUBLE_LEFT_ANGLE, BinaryExpressionKind::SHIFT_LEFT },
            { TokenKind::DOUBLE_RIGHT_ANGLE, BinaryExpressionKind::SHIFT_RIGHT },
            { TokenKind::TRIPLE_RIGHT_ANGLE, BinaryExpressionKind::SHIFT_RIGHT_UNSIGNED },
        });

        constexpr std::array additiveOperators = {
            TokenKind::PLUS,
            TokenKind::MINUS,
        };

        constexpr auto additiveExpressionKinds = std::to_array<std::pair<TokenKind, BinaryExpressionKind>>({
            { TokenKind::PLUS, BinaryExpressionKind::ADDITION },
            { TokenKind::MINUS, BinaryExpressionKind::SUBTRACTION },
        });

        constexpr std::array multiplicativeOperators = {
            TokenKind::ASTERISK,
            TokenKind::SLASH,
            TokenKind::DOUBLE_SLASH,
            TokenKind::PERCENT,
        };

        constexpr auto multiplicativeExpressionKinds = std::to_array<std::pair<TokenKind, BinaryExpressionKind>>({
            { TokenKind::ASTERISK, BinaryExpressionKind::MULTIPLICATION },
            { TokenKind::SLASH, BinaryExpressionKind::DIVISION },
            { TokenKind::DOUBLE_SLASH, BinaryExpressionKind::INTEGER_DIVISION },
            { TokenKind::PERCENT, BinaryExpressionKind::MODULO },
        });

        constexpr std::array unaryOperators = {
            TokenKind::PLUS,
            TokenKind::MINUS,
            TokenKind::TILDE,
            TokenKind::EXCLAMATION,
        };

        constexpr auto unaryExpressionKinds = std::to_array<std::pair<TokenKind, UnaryExpressionKind>>({
            { TokenKind::PLUS, UnaryExpressionKind::UNARY_PLUS },
            { TokenKind::MINUS, UnaryExpressionKind::UNARY_MINUS },
            { TokenKind::TILDE, UnaryExpressionKind::BITWISE_NOT },
            { TokenKind::EXCLAMATION, UnaryExpressionKind::LOGICAL_NOT },
        });

        constexpr std::array postfixOperators = {
            TokenKind::DOT,
            TokenKind::QUESTION_DOT,
            TokenKind::LEFT_PARENTHESIS,
            TokenKind::LEFT_BRACKET,
        };

        constexpr std::array literalStarters = {
            TokenKind::NUMBER, TokenKind::STRING, TokenKind::TRUE_LITERAL, TokenKind::FALSE_LITERAL, TokenKind::LEFT_BRACKET, TokenKind::LEFT_BRACE, TokenKind::SELECTOR_PREFIX,
        };

        constexpr std::array keywordExpressionStarters = {
            TokenKind::INT_TYPE,  TokenKind::LONG_TYPE, TokenKind::FLOAT_TYPE, TokenKind::DOUBLE_TYPE, TokenKind::BOOL_TYPE, TokenKind::STRING_TYPE, TokenKind::LIST_TYPE,
            TokenKind::DICT_TYPE, TokenKind::VOID_TYPE, TokenKind::THIS,       TokenKind::SUPER,       TokenKind::NONE,      TokenKind::CALLEE,      TokenKind::VERSION,
        };

        constexpr auto expressionKeywordMap = std::to_array<std::pair<TokenKind, ExpressionKeyword>>({
            { TokenKind::INT_TYPE, ExpressionKeyword::INT },
            { TokenKind::LONG_TYPE, ExpressionKeyword::LONG },
            { TokenKind::FLOAT_TYPE, ExpressionKeyword::FLOAT },
            { TokenKind::DOUBLE_TYPE, ExpressionKeyword::DOUBLE },
            { TokenKind::BOOL_TYPE, ExpressionKeyword::BOOLEAN },
            { TokenKind::STRING_TYPE, ExpressionKeyword::STRING },
            { TokenKind::LIST_TYPE, ExpressionKeyword::LIST },
            { TokenKind::DICT_TYPE, ExpressionKeyword::DICT },
            { TokenKind::VOID_TYPE, ExpressionKeyword::VOID },
            { TokenKind::THIS, ExpressionKeyword::THIS },
            { TokenKind::SUPER, ExpressionKeyword::SUPER },
            { TokenKind::NONE, ExpressionKeyword::NONE },
            { TokenKind::CALLEE, ExpressionKeyword::CALLEE },
            { TokenKind::VERSION, ExpressionKeyword::VERSION },
        });

        constexpr std::array assignmentOperators = {
            TokenKind::EQUAL,
            TokenKind::DOUBLE_QUESTION_EQUAL,
            TokenKind::PLUS_EQUAL,
            TokenKind::MINUS_EQUAL,
            TokenKind::ASTERISK_EQUAL,
            TokenKind::SLASH_EQUAL,
            TokenKind::DOUBLE_SLASH_EQUAL,
            TokenKind::PERCENT_EQUAL,
            TokenKind::DOUBLE_ASTERISK_EQUAL,
            TokenKind::AMPERSAND_EQUAL,
            TokenKind::PIPE_EQUAL,
            TokenKind::CARET_EQUAL,
            TokenKind::DOUBLE_LEFT_ANGLE_EQUAL,
            TokenKind::DOUBLE_RIGHT_ANGLE_EQUAL,
            TokenKind::TRIPLE_RIGHT_ANGLE_EQUAL,
        };

        constexpr auto assignmentOperatorMap = std::to_array<std::pair<TokenKind, AssignmentKind>>({
            { TokenKind::EQUAL, AssignmentKind::ASSIGNMENT },
            { TokenKind::DOUBLE_QUESTION_EQUAL, AssignmentKind::NULLISH_COALESCING_ASSIGNMENT },
            { TokenKind::PLUS_EQUAL, AssignmentKind::ADDITION_ASSIGNMENT },
            { TokenKind::MINUS_EQUAL, AssignmentKind::SUBTRACTION_ASSIGNMENT },
            { TokenKind::ASTERISK_EQUAL, AssignmentKind::MULTIPLICATION_ASSIGNMENT },
            { TokenKind::SLASH_EQUAL, AssignmentKind::DIVISION_ASSIGNMENT },
            { TokenKind::DOUBLE_SLASH_EQUAL, AssignmentKind::INTEGER_DIVISION_ASSIGNMENT },
            { TokenKind::PERCENT_EQUAL, AssignmentKind::MODULO_ASSIGNMENT },
            { TokenKind::DOUBLE_ASTERISK_EQUAL, AssignmentKind::EXPONENT_ASSIGNMENT },
            { TokenKind::AMPERSAND_EQUAL, AssignmentKind::BITWISE_AND_ASSIGNMENT },
            { TokenKind::PIPE_EQUAL, AssignmentKind::BITWISE_OR_ASSIGNMENT },
            { TokenKind::CARET_EQUAL, AssignmentKind::BITWISE_XOR_ASSIGNMENT },
            { TokenKind::DOUBLE_LEFT_ANGLE_EQUAL, AssignmentKind::SHIFT_LEFT_ASSIGNMENT },
            { TokenKind::DOUBLE_RIGHT_ANGLE_EQUAL, AssignmentKind::SHIFT_RIGHT_ASSIGNMENT },
            { TokenKind::TRIPLE_RIGHT_ANGLE_EQUAL, AssignmentKind::SHIFT_RIGHT_UNSIGNED_ASSIGNMENT },
        });

        constexpr auto selectorKindMap = std::to_array<std::pair<std::string_view, SelectorKind>>({
            { "@p", SelectorKind::NEAREST_PLAYER },
            { "@r", SelectorKind::RANDOM_PLAYER },
            { "@a", SelectorKind::ALL_PLAYERS },
            { "@e", SelectorKind::ALL_ENTITIES },
            { "@s", SelectorKind::CURRENT_EXECUTOR },
            { "@n", SelectorKind::NEAREST_ENTITY },
        });

        constexpr std::array controlFlowStarters = {
            TokenKind::IF,  TokenKind::UNLESS, TokenKind::SWITCH, TokenKind::LABEL,    TokenKind::WHILE,  TokenKind::DO,
            TokenKind::FOR, TokenKind::RETURN, TokenKind::BREAK,  TokenKind::CONTINUE, TokenKind::RELOAD,
        };

        constexpr auto commandPartKindMap = std::to_array<std::pair<TokenKind, CommandPartKind>>({
            { TokenKind::VANILLA_COMMAND, CommandPartKind::TEXT },
            { TokenKind::VANILLA_MACRO_ARGUMENT, CommandPartKind::MACRO_ARGUMENT },
            { TokenKind::EXPANDED_PLACEHOLDER, CommandPartKind::PLACEHOLDER },
        });

        template <astNode To, astNode From>
        std::unique_ptr<To> uniqueCast(std::unique_ptr<From>&& node) {
            To* raw = AstNode::cast<To>(node.get());
            if (!raw) return nullptr;
            node.release();
            return std::unique_ptr<To>(raw);
        }
    } // namespace

    ModuleParserResult::ModuleParserResult(std::unique_ptr<ModuleNode>&& moduleNode, std::vector<Diagnostic>&& errors) noexcept
        : moduleNode(std::move(moduleNode)),
          errors(std::move(errors)) {}

    std::unique_ptr<ModuleNode> ModuleParserResult::takeModuleNode() noexcept {
        return std::exchange(moduleNode, nullptr);
    }

    std::vector<Diagnostic> ModuleParserResult::takeErrors() noexcept {
        return std::exchange(errors, {});
    }

    ModuleParser::ModuleParser(std::span<Token> tokens, std::string_view moduleName, std::string_view moduleQualifiedName)
        : tokens(tokens),
          moduleName(moduleName),
          moduleQualifiedName(moduleQualifiedName) {}

    const Token& ModuleParser::peek(std::size_t index) const noexcept {
        if (offset + index < tokens.size()) {
            return tokens[offset + index];
        }

        return tokens.back();
    }

    SourceLocation ModuleParser::locate() const noexcept {
        SourceLocation loc = peek().locate();

        if (checkAny(rightAnglesWithoutEqual) || checkAny(rightAnglesWithEqual)) {
            loc.column += consumedRightAngles;
            loc.offset += consumedRightAngles;
            loc.length -= consumedRightAngles;
        }

        return loc;
    }

    bool ModuleParser::hasNextToken() const noexcept {
        return offset < tokens.size();
    }

    void ModuleParser::advance() noexcept {
        if (!hasNextToken()) return;

        offset++;
        consumedRightAngles = 0;
    }

    void ModuleParser::restore(std::size_t index) noexcept {
        offset = std::clamp<std::size_t>(index, 0, tokens.size());
        consumedRightAngles = 0;
    }

    bool ModuleParser::endsWithNewlineOrEof() const noexcept {
        if (offset == 0 || consumedRightAngles != 0) return false;

        return tokens[offset - 1].doesEndWithNewlineOrEof();
    }

    bool ModuleParser::check(TokenKind expectedKind) const noexcept {
        return peek().getKind() == expectedKind;
    }

    bool ModuleParser::checkGeneralizedIdentifier() const noexcept {
        return hasNextToken() && TokenKindUtil::isGeneralizedIdentifier(peek().getKind());
    }

    bool ModuleParser::checkAny(std::span<const TokenKind> expectedKinds) const noexcept {
        return hasNextToken() && std::ranges::contains(expectedKinds, peek().getKind());
    }

    bool ModuleParser::stmtEnd(StatementParsingContext context) const noexcept {
        return endsWithNewlineOrEof() || check(TokenKind::RIGHT_BRACE) || check(TokenKind::ELSE) || (context.allowWhileAsTerminator && check(TokenKind::WHILE));
    }

    bool ModuleParser::match(TokenKind expectedKind) noexcept {
        if (check(expectedKind)) {
            advance();
            return true;
        }

        return false;
    }

    bool ModuleParser::matchAny(std::span<const TokenKind> expectedKinds) noexcept {
        if (checkAny(expectedKinds)) {
            advance();
            return true;
        }

        return false;
    }

    bool ModuleParser::consumeRightAngle() noexcept {
        if (checkAny(rightAnglesWithoutEqual)) {
            consumedRightAngles++;
            if (consumedRightAngles == peek().locate().length) advance();

            return true;
        }

        if (checkAny(rightAnglesWithEqual)) {
            if (consumedRightAngles == peek().locate().length - 1) return false;
            consumedRightAngles++;

            return true;
        }

        return false;
    }

    bool ModuleParser::consumeEqual() noexcept {
        if (match(TokenKind::EQUAL)) return true;
        if (checkAny(rightAnglesWithEqual) && consumedRightAngles == peek().locate().length - 1) {
            advance();
            return true;
        }

        return false;
    }

    std::unique_ptr<IdentifierNode> ModuleParser::constructCurrentIdentifierNode() noexcept {
        SourceLocation firstLoc = locate();
        std::string nameValue = std::string(peek().getValue());
        advance();
        SourceLocation lastLoc = locate();

        return std::make_unique<IdentifierNode>(std::move(nameValue), firstLoc, lastLoc);
    }

    ModuleParserResult ModuleParser::parse() {
        try {
            auto result = parseModule();
            return ModuleParserResult{ std::move(result.moduleNode), {} };
        } catch (const SyntaxError& e) {
            Diagnostic d(DiagnosticPhase::SYNTAX, DiagnosticSeverity::ERROR, e.location, e.what());
            return ModuleParserResult(nullptr, { std::move(d) });
        }
    }

    ModuleParsingResult ModuleParser::parseModule() {
        std::vector<std::unique_ptr<ImportDeclarationNode>> importDeclarations;
        std::vector<std::unique_ptr<DeclarationNode>> declarations;

        const Token& eofToken = tokens.back();
        if (!eofToken.getPrevComments().empty()) {
            std::string_view lastComment = eofToken.getPrevComments().back();
            if (lastComment.starts_with("#*") && (lastComment.size() < 4 || !lastComment.ends_with("*#"))) {
                throw SyntaxError("Unterminated multi-line comment", eofToken.locate());
            }
        }

        SourceLocation firstLoc = locate();

        while (check(TokenKind::IMPORT)) {
            auto result = parseImportDeclaration();
            importDeclarations.emplace_back(std::move(result.declaration));
        }

        while (!check(TokenKind::END_OF_FILE)) {
            auto result = parseTopIdentifierDeclaration();
            declarations.emplace_back(std::move(result.declaration));
        }

        SourceLocation lastLoc = locate();
        auto node = std::make_unique<ModuleNode>(std::string(moduleName), std::string(moduleQualifiedName), std::move(importDeclarations), std::move(declarations), firstLoc, lastLoc);

        return { .moduleNode = std::move(node) };
    }

    MetadataParsingResult ModuleParser::parseMetadata() {
        if (!match(TokenKind::METADATA)) {
            throw SyntaxError("Expected 'metadata' keyword", locate());
        }

        if (!match(TokenKind::LEFT_BRACKET)) {
            throw SyntaxError("Expected '['", locate());
        }

        auto result = parseMetadataItemList();

        if (!match(TokenKind::RIGHT_BRACKET)) {
            throw SyntaxError("Expected ']'", locate());
        }

        return { .metadataItems = std::move(result.metadataItems) };
    }

    MetadataItemListParsingResult ModuleParser::parseMetadataItemList() {
        std::vector<MetadataItem> items;

        do {
            auto result = parseMetadataItem();
            items.emplace_back(std::move(result.metadataItem));
        } while (match(TokenKind::COMMA));

        return { .metadataItems = std::move(items) };
    }

    MetadataItemParsingResult ModuleParser::parseMetadataItem() {
        MetadataItem item;

        if (!checkGeneralizedIdentifier()) {
            throw SyntaxError("Expected metadata item key", locate());
        }

        item.key = constructCurrentIdentifierNode();

        if (match(TokenKind::LEFT_PARENTHESIS)) {
            auto valueListResult = parseMetadataItemValueList();

            if (!match(TokenKind::RIGHT_PARENTHESIS)) {
                throw SyntaxError("Expected ')'", locate());
            }

            item.values = std::move(valueListResult.values);
        }

        return { .metadataItem = std::move(item) };
    }

    MetadataItemValueListParsingResult ModuleParser::parseMetadataItemValueList() {
        std::vector<std::unique_ptr<LiteralExpressionNode>> values;

        do {
            auto result = parseLiteral();
            values.emplace_back(std::move(result.expression));
        } while (match(TokenKind::COMMA));

        return { .values = std::move(values) };
    }

    TypeListParsingResult ModuleParser::parseTypeList() {
        std::vector<std::unique_ptr<TypeAnnotationNode>> types;

        do {
            auto result = parseType();
            types.emplace_back(std::move(result.type));
        } while (match(TokenKind::COMMA));

        return { .commaSeparated = types.size() > 1, .types = std::move(types) };
    }

    TypeParsingResult ModuleParser::parseType() {
        if (check(TokenKind::FUNC)) {
            auto result = parseFunctionType();

            return { .type = std::move(result.type) };
        }

        auto result = parseNonFunctionType();

        return { .type = std::move(result.type) };
    }

    FunctionTypeParsingResult ModuleParser::parseFunctionType() {
        std::vector<std::unique_ptr<TypeAnnotationNode>> params;
        std::unique_ptr<TypeAnnotationNode> ret;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::FUNC)) {
            throw SyntaxError("Expected 'func' keyword", locate());
        }

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        if (!check(TokenKind::RIGHT_PARENTHESIS)) {
            auto paramsResult = parseTypeList();
            params = std::move(paramsResult.types);
        }

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        if (!match(TokenKind::ARROW)) {
            throw SyntaxError("Expected '->'", locate());
        }

        auto retResult = parseType();
        ret = std::move(retResult.type);

        SourceLocation lastLoc = locate();

        return { .type = std::make_unique<FunctionTypeAnnotationNode>(std::move(params), std::move(ret), firstLoc, lastLoc) };
    }

    NonFunctionTypeParsingResult ModuleParser::parseNonFunctionType() {
        std::unique_ptr<TypeAnnotationNode> unwrapped;

        SourceLocation firstLoc = locate();

        auto result = parseUnwrappedType();
        unwrapped = std::move(result.type);

        if (match(TokenKind::QUESTION)) {
            SourceLocation lastLoc = locate();
            return { .type = std::make_unique<OptionalTypeAnnotationNode>(std::move(unwrapped), firstLoc, lastLoc) };
        }

        return { .type = std::move(unwrapped) };
    }

    UnwrappedTypeParsingResult ModuleParser::parseUnwrappedType() {
        SourceLocation firstLoc = locate();

        if (checkAny(primitiveTypes)) {
            auto result = parsePrimitiveType();
            SourceLocation lastLoc = locate();
            return { .type = std::make_unique<PrimitiveTypeAnnotationNode>(result.typeKind, firstLoc, lastLoc) };
        }

        if (match(TokenKind::LEFT_PARENTHESIS)) {
            auto result = parseType();

            if (!match(TokenKind::RIGHT_PARENTHESIS)) {
                throw SyntaxError("Expected ')'", locate());
            }

            return { .type = std::move(result.type) };
        }

        auto result = parseCustomizedType();

        return { .type = std::move(result.type) };
    }

    PrimitiveTypeParsingResult ModuleParser::parsePrimitiveType() {
        if (!checkAny(primitiveTypes)) {
            throw SyntaxError("Expected primitive type", locate());
        }

        PrimitiveTypeKind kind = std::ranges::find(primitiveTypeKindMap, peek().getKind(), &std::pair<TokenKind, PrimitiveTypeKind>::first)->second;
        advance();

        return { .typeKind = kind };
    }

    CustomizedTypeParsingResult ModuleParser::parseCustomizedType() {
        std::vector<CustomizedTypePartItem> parts;

        SourceLocation firstLoc = locate();

        do {
            if (!check(TokenKind::IDENTIFIER)) {
                throw SyntaxError("Expected identifier", locate());
            }

            CustomizedTypePartItem part;
            part.name = constructCurrentIdentifierNode();

            if (match(TokenKind::LEFT_ANGLE)) {
                auto result = parseTypeList();
                part.genericArguments = std::move(result.types);

                if (!consumeRightAngle()) {
                    throw SyntaxError("Expected '>'", locate());
                }
            }

            parts.emplace_back(std::move(part));
        } while (match(TokenKind::DOT));

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<CustomizedTypeAnnotationNode>(std::move(parts), firstLoc, lastLoc);

        return { .type = std::move(node) };
    }

    GenericParameterListParsingResult ModuleParser::parseGenericParameterList() {
        std::vector<GenericParameterItem> parameters;

        do {
            auto result = parseGenericParameter();
            parameters.emplace_back(std::move(result.parameter));
        } while (match(TokenKind::COMMA));

        return { .parameters = std::move(parameters) };
    }

    GenericParameterParsingResult ModuleParser::parseGenericParameter() {
        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }

        auto name = constructCurrentIdentifierNode();

        if (match(TokenKind::COLON) && !match(TokenKind::TYPE)) {
            throw SyntaxError("Expected 'type' keyword", locate());
        }

        return { .parameter = { .name = std::move(name) } };
    }

    ImportDeclarationParsingResult ModuleParser::parseImportDeclaration() {
        SourceLocation firstLoc = locate();

        if (!match(TokenKind::IMPORT)) {
            throw SyntaxError("Expected 'import' keyword", locate());
        }

        auto result = parseImportPath();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ImportDeclarationNode>(std::move(result.item), firstLoc, lastLoc);

        if (!endsWithNewlineOrEof()) {
            throw SyntaxError("Expected newline", locate());
        }

        return { .declaration = std::move(node) };
    }

    ImportPathParsingResult ModuleParser::parseImportPath() {
        ImportPathItem item;
        std::vector<std::unique_ptr<IdentifierNode>> namePrefix;

        while (true) {
            if (!check(TokenKind::IDENTIFIER)) {
                throw SyntaxError("Expected identifier", locate());
            }
            namePrefix.emplace_back(constructCurrentIdentifierNode());

            if (!match(TokenKind::DOT)) {
                break;
            }

            if (match(TokenKind::ASTERISK)) {
                item = {
                    .namePrefix = std::move(namePrefix),
                    .nameSuffixes = {},
                    .alias = nullptr,
                    .self = false,
                    .wildcard = true,
                };

                return { .item = std::move(item) };
            }

            if (check(TokenKind::IDENTIFIER)) {
                continue;
            }

            if (check(TokenKind::LEFT_BRACE)) {
                break;
            }

            throw SyntaxError("Expected identifier, '*' or '{'", locate());
        }

        if (match(TokenKind::AS)) {
            if (!check(TokenKind::IDENTIFIER)) {
                throw SyntaxError("Expected identifier", locate());
            }
            std::unique_ptr<IdentifierNode> alias = constructCurrentIdentifierNode();

            item = {
                .namePrefix = std::move(namePrefix),
                .nameSuffixes = {},
                .alias = std::move(alias),
                .self = false,
                .wildcard = false,
            };

            return { .item = std::move(item) };
        }

        if (match(TokenKind::LEFT_BRACE)) {

            auto listResult = parseImportPathList();

            item = {
                .namePrefix = std::move(namePrefix),
                .nameSuffixes = std::move(listResult.items),
                .alias = nullptr,
                .self = false,
                .wildcard = false,
            };

            if (!match(TokenKind::RIGHT_BRACE)) {
                throw SyntaxError("Expected '}'", locate());
            }

            return { .item = std::move(item) };
        }

        item = {
            .namePrefix = std::move(namePrefix),
            .nameSuffixes = {},
            .alias = nullptr,
            .self = false,
            .wildcard = false,
        };

        return { .item = std::move(item) };
    }

    ImportPathListParsingResult ModuleParser::parseImportPathList() {
        std::vector<ImportPathItem> items;

        do {
            auto itemResult = parseImportPathItem();
            items.emplace_back(std::move(itemResult.item));
        } while (match(TokenKind::COMMA));

        return { .items = std::move(items) };
    }

    ImportPathItemParsingResult ModuleParser::parseImportPathItem() {
        ImportPathItem item;
        std::vector<std::unique_ptr<IdentifierNode>> namePrefix;
        std::unique_ptr<IdentifierNode> alias; // nullptr if no alias

        if (check(TokenKind::SELF)) {
            namePrefix.emplace_back(constructCurrentIdentifierNode());

            if (match(TokenKind::AS)) {
                if (!check(TokenKind::IDENTIFIER)) {
                    throw SyntaxError("Expected identifier", locate());
                }
                alias = constructCurrentIdentifierNode();
            }

            item = {
                .namePrefix = std::move(namePrefix),
                .nameSuffixes = {},
                .alias = std::move(alias),
                .self = true,
                .wildcard = false,
            };

            return { .item = std::move(item) };
        }

        if (check(TokenKind::ASTERISK)) {
            namePrefix.emplace_back(constructCurrentIdentifierNode());

            item = {
                .namePrefix = std::move(namePrefix),
                .nameSuffixes = {},
                .alias = nullptr,
                .self = false,
                .wildcard = true,
            };

            return { .item = std::move(item) };
        }

        auto result = parseImportPath();

        return { .item = std::move(result.item) };
    }

    TopIdentifierDeclarationParsingResult ModuleParser::parseTopIdentifierDeclaration() {
        std::vector<MetadataItem> metadataItems;
        auto accessModifier = AccessModifier::PUBLIC;
        SourceLocation firstLoc = locate();

        if (check(TokenKind::METADATA)) {
            auto result = parseMetadata();
            metadataItems = std::move(result.metadataItems);
        }

        if (match(TokenKind::PACKAGE)) {
            accessModifier = AccessModifier::PACKAGE;
        } else if (match(TokenKind::PRIVATE)) {
            accessModifier = AccessModifier::PRIVATE;
        }

        if (check(TokenKind::LET)) {
            VariableDeclarationParsingContext context{
                .context = Context::MODULE,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseVariableDeclaration(std::move(context));

            SourceLocation lastLoc = locate();
            result.declaration->resetLocation(firstLoc, lastLoc);

            if (!endsWithNewlineOrEof()) {
                throw SyntaxError("Expected newline", locate());
            }

            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::CONST_KEYWORD)) {
            ConstantDeclarationParsingContext context{
                .context = Context::MODULE,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseConstantDeclaration(std::move(context));

            SourceLocation lastLoc = locate();
            result.declaration->resetLocation(firstLoc, lastLoc);

            if (!endsWithNewlineOrEof()) {
                throw SyntaxError("Expected newline", locate());
            }

            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::FUNC)) {
            FunctionDeclarationParsingContext context{
                .kind = FunctionKind::FUNCTION,
                .context = Context::MODULE,
                .accessModifier = accessModifier,
                .receiverKind = FunctionReceiverKind::STATIC,
                .includeOverrideKeyword = false,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseFunctionDeclaration(std::move(context));

            SourceLocation lastLoc = locate();
            result.declaration->resetLocation(firstLoc, lastLoc);

            if (!endsWithNewlineOrEof()) {
                throw SyntaxError("Expected newline", locate());
            }

            return { .declaration = std::move(result.declaration) };
        }

        if (checkAny(typeDeclStarters)) {
            TypeDeclarationParsingContext context{
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseTypeDeclaration(std::move(context));

            SourceLocation lastLoc = locate();
            result.declaration->resetLocation(firstLoc, lastLoc);

            if (!endsWithNewlineOrEof()) {
                throw SyntaxError("Expected newline", locate());
            }

            return { .declaration = std::move(result.declaration) };
        }

        throw SyntaxError("Expected declaration", locate());
    }

    VariableDeclarationParsingResult ModuleParser::parseVariableDeclaration(VariableDeclarationParsingContext context) {
        SourceLocation firstLoc = locate();

        auto primaryResult = parseLetPrimary();

        if (!consumeEqual()) {
            throw SyntaxError("Expected '='", locate());
        }
        auto initializerResult = parseExpression();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ValueDeclarationNode>(
            ValueKind::VARIABLE,
            context.context,
            context.accessModifier,
            std::move(primaryResult.name),
            std::move(primaryResult.type),
            std::move(initializerResult.expression),
            false,
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    ConstantDeclarationParsingResult ModuleParser::parseConstantDeclaration(ConstantDeclarationParsingContext context) {
        SourceLocation firstLoc = locate();

        auto primaryResult = parseConstPrimary();

        if (!consumeEqual()) {
            throw SyntaxError("Expected '='", locate());
        }

        auto initializerResult = parseExpression();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ValueDeclarationNode>(
            ValueKind::CONSTANT,
            context.context,
            context.accessModifier,
            std::move(primaryResult.name),
            std::move(primaryResult.type),
            std::move(initializerResult.expression),
            false,
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    FunctionDeclarationParsingResult ModuleParser::parseFunctionDeclaration(FunctionDeclarationParsingContext context) {
        SourceLocation firstLoc = locate();

        auto headerResult = parseFunctionHeader();
        auto bodyResult = parseFunctionBody();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<FunctionDeclarationNode>(
            context.kind,
            context.context,
            context.accessModifier,
            context.receiverKind,
            context.includeOverrideKeyword,
            std::move(headerResult.name),
            std::move(headerResult.parameters),
            std::move(headerResult.returnType),
            std::move(bodyResult.body),
            std::move(headerResult.genericParameters),
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    TypeDeclarationParsingResult ModuleParser::parseTypeDeclaration(TypeDeclarationParsingContext context) {
        if (check(TokenKind::STRUCT)) {
            StructDeclarationParsingContext structContext{
                .accessModifier = context.accessModifier,
                .metadataItems = std::move(context.metadataItems),
            };

            auto result = parseStructDeclaration(std::move(structContext));

            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::CLASS) || check(TokenKind::FINAL)) {
            ClassDeclarationParsingContext classContext{
                .accessModifier = context.accessModifier,
                .metadataItems = std::move(context.metadataItems),
            };

            auto result = parseClassDeclaration(std::move(classContext));

            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::INTERFACE)) {
            InterfaceDeclarationParsingContext interfaceContext{
                .accessModifier = context.accessModifier,
                .metadataItems = std::move(context.metadataItems),
            };

            auto result = parseInterfaceDeclaration(std::move(interfaceContext));

            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::ENUM)) {
            EnumDeclarationParsingContext enumContext{
                .accessModifier = context.accessModifier,
                .metadataItems = std::move(context.metadataItems),
            };

            auto result = parseEnumDeclaration(std::move(enumContext));

            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::OPAQUE)) {
            OpaqueDeclarationParsingContext opaqueContext{
                .accessModifier = context.accessModifier,
                .metadataItems = std::move(context.metadataItems),
            };

            auto result = parseOpaqueDeclaration(std::move(opaqueContext));

            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::TYPE)) {
            TypeAliasDeclarationParsingContext typeAliasContext{
                .accessModifier = context.accessModifier,
                .metadataItems = std::move(context.metadataItems),
            };

            auto result = parseTypeAliasDeclaration(std::move(typeAliasContext));

            return { .declaration = std::move(result.declaration) };
        }

        throw SyntaxError("Expected type declaration", locate());
    }

    StructDeclarationParsingResult ModuleParser::parseStructDeclaration(StructDeclarationParsingContext context) {
        std::unique_ptr<IdentifierNode> name;
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces;
        std::vector<GenericParameterItem> genericParameters;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::STRUCT)) {
            throw SyntaxError("Expected 'struct' keyword", locate());
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        name = constructCurrentIdentifierNode();

        if (match(TokenKind::LEFT_ANGLE)) {
            auto result = parseGenericParameterList();
            genericParameters = std::move(result.parameters);

            if (!consumeRightAngle()) {
                throw SyntaxError("Expected '>'", locate());
            }
        }

        if (match(TokenKind::IMPLEMENTS)) {
            auto result = parseTypeList();
            implementedInterfaces = std::move(result.types);
        }

        auto result = parseStructBody();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<StructDeclarationNode>(
            context.accessModifier,
            std::move(name),
            std::move(implementedInterfaces),
            std::move(result.instanceProperties),
            std::move(result.instanceMethods),
            std::move(result.constructors),
            std::move(result.operators),
            std::move(result.staticProperties),
            std::move(result.staticMethods),
            std::move(genericParameters),
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    ClassDeclarationParsingResult ModuleParser::parseClassDeclaration(ClassDeclarationParsingContext context) {
        bool final = false;
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<TypeAnnotationNode> baseClass;
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces;
        std::vector<GenericParameterItem> genericParameters;

        SourceLocation firstLoc = locate();

        if (match(TokenKind::FINAL)) {
            final = true;
        }

        if (!match(TokenKind::CLASS)) {
            throw SyntaxError("Expected 'class' keyword", locate());
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        name = constructCurrentIdentifierNode();

        if (match(TokenKind::LEFT_ANGLE)) {
            auto result = parseGenericParameterList();
            genericParameters = std::move(result.parameters);

            if (!consumeRightAngle()) {
                throw SyntaxError("Expected '>'", locate());
            }
        }

        if (match(TokenKind::EXTENDS)) {
            auto result = parseType();
            baseClass = std::move(result.type);
        }

        if (match(TokenKind::IMPLEMENTS)) {
            auto result = parseTypeList();
            implementedInterfaces = std::move(result.types);
        }

        auto result = parseClassBody();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ClassDeclarationNode>(
            context.accessModifier,
            final,
            std::move(name),
            std::move(baseClass),
            std::move(implementedInterfaces),
            std::move(result.instanceProperties),
            std::move(result.instanceMethods),
            std::move(result.constructors),
            std::move(result.operators),
            std::move(result.staticProperties),
            std::move(result.staticMethods),
            std::move(genericParameters),
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    InterfaceDeclarationParsingResult ModuleParser::parseInterfaceDeclaration(InterfaceDeclarationParsingContext context) {
        std::unique_ptr<IdentifierNode> name;
        std::vector<GenericParameterItem> genericParameters;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::INTERFACE)) {
            throw SyntaxError("Expected 'interface' keyword", locate());
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        name = constructCurrentIdentifierNode();

        if (match(TokenKind::LEFT_ANGLE)) {
            auto result = parseGenericParameterList();
            genericParameters = std::move(result.parameters);

            if (!consumeRightAngle()) {
                throw SyntaxError("Expected '>'", locate());
            }
        }

        auto result = parseInterfaceBody();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<InterfaceDeclarationNode>(
            context.accessModifier,
            std::move(name),
            std::move(result.methods),
            std::move(result.operators),
            std::move(genericParameters),
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    EnumDeclarationParsingResult ModuleParser::parseEnumDeclaration(EnumDeclarationParsingContext context) {
        std::unique_ptr<IdentifierNode> name;
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces;
        std::vector<GenericParameterItem> genericParameters;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::ENUM)) {
            throw SyntaxError("Expected 'enum' keyword", locate());
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        name = constructCurrentIdentifierNode();

        if (match(TokenKind::LEFT_ANGLE)) {
            auto result = parseGenericParameterList();
            genericParameters = std::move(result.parameters);

            if (!consumeRightAngle()) {
                throw SyntaxError("Expected '>'", locate());
            }
        }

        if (match(TokenKind::IMPLEMENTS)) {
            auto result = parseTypeList();
            implementedInterfaces = std::move(result.types);
        }

        auto result = parseEnumBody();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<EnumDeclarationNode>(
            context.accessModifier,
            std::move(name),
            std::move(result.members),
            std::move(implementedInterfaces),
            std::move(result.instanceMethods),
            std::move(result.operators),
            std::move(result.staticProperties),
            std::move(result.staticMethods),
            std::move(genericParameters),
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    OpaqueDeclarationParsingResult ModuleParser::parseOpaqueDeclaration(OpaqueDeclarationParsingContext context) {
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<TypeAnnotationNode> baseOpaqueType;
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces;
        std::vector<GenericParameterItem> genericParameters;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::OPAQUE)) {
            throw SyntaxError("Expected 'opaque' keyword", locate());
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        name = constructCurrentIdentifierNode();

        if (match(TokenKind::LEFT_ANGLE)) {
            auto result = parseGenericParameterList();
            genericParameters = std::move(result.parameters);

            if (!consumeRightAngle()) {
                throw SyntaxError("Expected '>'", locate());
            }
        }

        if (match(TokenKind::EXTENDS)) {
            auto result = parseType();
            baseOpaqueType = std::move(result.type);
        }

        if (match(TokenKind::IMPLEMENTS)) {
            auto result = parseTypeList();
            implementedInterfaces = std::move(result.types);
        }

        auto result = parseOpaqueBody();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<OpaqueDeclarationNode>(
            context.accessModifier,
            std::move(name),
            std::move(baseOpaqueType),
            std::move(implementedInterfaces),
            std::move(result.instanceMethods),
            std::move(result.operators),
            std::move(result.staticMethods),
            std::move(genericParameters),
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    TypeAliasDeclarationParsingResult ModuleParser::parseTypeAliasDeclaration(TypeAliasDeclarationParsingContext context) {
        std::unique_ptr<IdentifierNode> typeAliasDeclName;
        std::vector<GenericParameterItem> genericParameters;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::TYPE)) {
            throw SyntaxError("Expected 'type' keyword", locate());
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        typeAliasDeclName = constructCurrentIdentifierNode();

        if (match(TokenKind::LEFT_ANGLE)) {
            auto result = parseGenericParameterList();
            genericParameters = std::move(result.parameters);

            if (!consumeRightAngle()) {
                throw SyntaxError("Expected '>'", locate());
            }
        }

        if (!consumeEqual()) {
            throw SyntaxError("Expected '='", locate());
        }

        auto result = parseType();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<TypeAliasDeclarationNode>(
            context.accessModifier,
            std::move(typeAliasDeclName),
            std::move(result.type),
            std::move(genericParameters),
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    LetPrimaryParsingResult ModuleParser::parseLetPrimary() {
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<TypeAnnotationNode> type;

        if (!match(TokenKind::LET)) {
            throw SyntaxError("Expected 'let' keyword", locate());
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        name = constructCurrentIdentifierNode();

        if (match(TokenKind::COLON)) {
            auto typeResult = parseType();
            type = std::move(typeResult.type);
        }

        return { .name = std::move(name), .type = std::move(type) };
    }

    ConstPrimaryParsingResult ModuleParser::parseConstPrimary() {
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<TypeAnnotationNode> type;

        if (!match(TokenKind::CONST_KEYWORD)) {
            throw SyntaxError("Expected 'const' keyword", locate());
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        name = constructCurrentIdentifierNode();

        if (match(TokenKind::COLON)) {
            auto typeResult = parseType();
            type = std::move(typeResult.type);
        }

        return { .name = std::move(name), .type = std::move(type) };
    }

    FunctionHeaderParsingResult ModuleParser::parseFunctionHeader() {
        std::unique_ptr<IdentifierNode> name;
        std::vector<GenericParameterItem> genericParameters;
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;
        std::unique_ptr<TypeAnnotationNode> returnType;

        if (!match(TokenKind::FUNC)) {
            throw SyntaxError("Expected 'func' keyword", locate());
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        name = constructCurrentIdentifierNode();

        if (match(TokenKind::LEFT_ANGLE)) {
            auto result = parseGenericParameterList();
            genericParameters = std::move(result.parameters);

            if (!consumeRightAngle()) {
                throw SyntaxError("Expected '>'", locate());
            }
        }

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        if (!check(TokenKind::RIGHT_PARENTHESIS)) {
            auto parameterListResult = parseParameterList();
            parameters = std::move(parameterListResult.parameters);
        }

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        if (match(TokenKind::ARROW)) {
            auto typeResult = parseType();
            returnType = std::move(typeResult.type);
        }

        return {
            .name = std::move(name),
            .genericParameters = std::move(genericParameters),
            .parameters = std::move(parameters),
            .returnType = std::move(returnType),
        };
    }

    FunctionBodyParsingResult ModuleParser::parseFunctionBody() {
        std::vector<std::unique_ptr<StatementNode>> stmts;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::LEFT_BRACE)) {
            throw SyntaxError("Expected '{'", locate());
        }

        while (!check(TokenKind::RIGHT_BRACE)) {
            auto result = parseStatement();
            stmts.emplace_back(std::move(result.statement));
        }

        if (!match(TokenKind::RIGHT_BRACE)) {
            throw SyntaxError("Expected '}'", locate());
        }

        SourceLocation lastLoc = locate();

        auto body = std::make_unique<BlockStatementNode>(std::move(stmts), firstLoc, lastLoc, std::vector<MetadataItem>{});

        return { .body = std::move(body) };
    }

    ParameterListParsingResult ModuleParser::parseParameterList() {
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;

        do {
            auto result = parseParameter();
            parameters.emplace_back(std::move(result.declaration));
        } while (match(TokenKind::COMMA));

        return { .parameters = std::move(parameters) };
    }

    ParameterParsingResult ModuleParser::parseParameter() {
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<TypeAnnotationNode> type;
        std::unique_ptr<ExpressionNode> initializer;

        SourceLocation firstLoc = locate();

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        name = constructCurrentIdentifierNode();

        if (!match(TokenKind::COLON)) {
            throw SyntaxError("Expected ':'", locate());
        }

        auto typeResult = parseType();
        type = std::move(typeResult.type);

        if (consumeEqual()) {
            auto result = parseExpression({ .allowCommaAsSeparator = true });
            initializer = std::move(result.expression);
        }

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ValueDeclarationNode>(
            ValueKind::PARAMETER,
            Context::FUNCTION,
            AccessModifier::PUBLIC,
            std::move(name),
            std::move(type),
            std::move(initializer),
            false,
            firstLoc,
            lastLoc,
            std::vector<MetadataItem>{}
        );

        return { .declaration = std::move(node) };
    }

    StructBodyParsingResult ModuleParser::parseStructBody() {
        std::vector<std::unique_ptr<ValueDeclarationNode>> instanceProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> constructors;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;
        std::vector<std::unique_ptr<ValueDeclarationNode>> staticProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;

        if (!match(TokenKind::LEFT_BRACE)) {
            throw SyntaxError("Expected '{'", locate());
        }

        while (!check(TokenKind::RIGHT_BRACE)) {
            auto result = parseStructMember();

            if (auto decl = uniqueCast<ValueDeclarationNode>(std::move(result.declaration))) {
                auto kind = decl->getKind();

                if (kind == ValueKind::STATIC_PROPERTY || kind == ValueKind::STATIC_CONST_PROPERTY) {
                    staticProperties.emplace_back(std::move(decl));
                } else {
                    instanceProperties.emplace_back(std::move(decl));
                }
            } else if (auto decl = uniqueCast<FunctionDeclarationNode>(std::move(result.declaration))) {
                auto kind = decl->getKind();
                auto receiverKind = decl->getReceiverKind();

                if (receiverKind == FunctionReceiverKind::STATIC) {
                    staticMethods.emplace_back(std::move(decl));
                } else if (kind == FunctionKind::FUNCTION) {
                    instanceMethods.emplace_back(std::move(decl));
                } else if (kind == FunctionKind::CONSTRUCTOR) {
                    constructors.emplace_back(std::move(decl));
                } else {
                    operators.emplace_back(std::move(decl));
                }
            }
        }

        if (!match(TokenKind::RIGHT_BRACE)) {
            throw SyntaxError("Expected '}'", locate());
        }

        return {
            .instanceProperties = std::move(instanceProperties),
            .instanceMethods = std::move(instanceMethods),
            .constructors = std::move(constructors),
            .operators = std::move(operators),
            .staticProperties = std::move(staticProperties),
            .staticMethods = std::move(staticMethods),
        };
    }

    StructMemberParsingResult ModuleParser::parseStructMember() {
        std::vector<MetadataItem> metadataItems;
        auto accessModifier = AccessModifier::PUBLIC;

        SourceLocation firstLoc = locate();

        if (check(TokenKind::METADATA)) {
            auto result = parseMetadata();
            metadataItems = std::move(result.metadataItems);
        }

        if (match(TokenKind::PRIVATE)) {
            accessModifier = AccessModifier::PRIVATE;
        } else {
            match(TokenKind::PUBLIC);
        }

        if (check(TokenKind::STATIC)) {
            if (peek(1).getKind() == TokenKind::FUNC) {
                MethodParsingContext context{
                    .context = Context::STRUCT,
                    .accessModifier = accessModifier,
                    .metadataItems = std::move(metadataItems),
                };
                auto result = parseMethod(std::move(context));

                SourceLocation lastLoc = locate();

                result.declaration->resetLocation(firstLoc, lastLoc);
                return { .declaration = std::move(result.declaration) };
            }

            StructPropertyParsingContext context{
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseStructProperty(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::OVERRIDE)) {
            if (peek(1).getKind() == TokenKind::FUNC && peek(2).getKind() == TokenKind::OP) {
                OperatorParsingContext context{
                    .context = Context::STRUCT,
                    .accessModifier = accessModifier,
                    .metadataItems = std::move(metadataItems),
                };
                auto result = parseOperator(std::move(context));

                SourceLocation lastLoc = locate();

                result.declaration->resetLocation(firstLoc, lastLoc);
                return { .declaration = std::move(result.declaration) };
            }

            MethodParsingContext context{
                .context = Context::STRUCT,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseMethod(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::IDENTIFIER)) {
            StructPropertyParsingContext context{
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseStructProperty(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::FUNC) && peek(1).getKind() == TokenKind::INIT) {
            ConstructorParsingContext context{
                .context = Context::STRUCT,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseConstructor(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::FUNC) && peek(1).getKind() == TokenKind::OP) {
            OperatorParsingContext context{
                .context = Context::STRUCT,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseOperator(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::FUNC)) {
            MethodParsingContext context{
                .context = Context::STRUCT,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseMethod(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        throw SyntaxError("Expected struct member", locate());
    }

    ClassBodyParsingResult ModuleParser::parseClassBody() {
        std::vector<std::unique_ptr<ValueDeclarationNode>> instanceProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> constructors;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;
        std::vector<std::unique_ptr<ValueDeclarationNode>> staticProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;

        if (!match(TokenKind::LEFT_BRACE)) {
            throw SyntaxError("Expected '{'", locate());
        }

        while (!check(TokenKind::RIGHT_BRACE)) {
            auto result = parseClassMember();

            if (auto decl = uniqueCast<ValueDeclarationNode>(std::move(result.declaration))) {
                auto kind = decl->getKind();

                if (kind == ValueKind::STATIC_PROPERTY || kind == ValueKind::STATIC_CONST_PROPERTY) {
                    staticProperties.emplace_back(std::move(decl));
                } else {
                    instanceProperties.emplace_back(std::move(decl));
                }
            } else if (auto decl = uniqueCast<FunctionDeclarationNode>(std::move(result.declaration))) {
                auto kind = decl->getKind();
                auto receiverKind = decl->getReceiverKind();

                if (receiverKind == FunctionReceiverKind::STATIC) {
                    staticMethods.emplace_back(std::move(decl));
                } else if (kind == FunctionKind::FUNCTION) {
                    instanceMethods.emplace_back(std::move(decl));
                } else if (kind == FunctionKind::CONSTRUCTOR) {
                    constructors.emplace_back(std::move(decl));
                } else {
                    operators.emplace_back(std::move(decl));
                }
            }
        }

        if (!match(TokenKind::RIGHT_BRACE)) {
            throw SyntaxError("Expected '}'", locate());
        }

        return {
            .instanceProperties = std::move(instanceProperties),
            .instanceMethods = std::move(instanceMethods),
            .constructors = std::move(constructors),
            .operators = std::move(operators),
            .staticProperties = std::move(staticProperties),
            .staticMethods = std::move(staticMethods),
        };
    }

    ClassMemberParsingResult ModuleParser::parseClassMember() {
        std::vector<MetadataItem> metadataItems;
        auto accessModifier = AccessModifier::PUBLIC;

        SourceLocation firstLoc = locate();

        if (check(TokenKind::METADATA)) {
            auto result = parseMetadata();
            metadataItems = std::move(result.metadataItems);
        }

        if (match(TokenKind::PRIVATE)) {
            accessModifier = AccessModifier::PRIVATE;
        } else if (match(TokenKind::PROTECTED)) {
            accessModifier = AccessModifier::PROTECTED;
        } else {
            match(TokenKind::PUBLIC);
        }

        if (check(TokenKind::STATIC)) {
            if (peek(1).getKind() == TokenKind::FUNC) {
                MethodParsingContext context{
                    .context = Context::CLASS,
                    .accessModifier = accessModifier,
                    .metadataItems = std::move(metadataItems),
                };
                auto result = parseMethod(std::move(context));

                SourceLocation lastLoc = locate();

                result.declaration->resetLocation(firstLoc, lastLoc);
                return { .declaration = std::move(result.declaration) };
            }

            ClassPropertyParsingContext context{
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseClassProperty(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::OVERRIDE)) {
            if (peek(1).getKind() == TokenKind::FUNC && peek(2).getKind() == TokenKind::OP) {
                OperatorParsingContext context{
                    .context = Context::CLASS,
                    .accessModifier = accessModifier,
                    .metadataItems = std::move(metadataItems),
                };
                auto result = parseOperator(std::move(context));

                SourceLocation lastLoc = locate();

                result.declaration->resetLocation(firstLoc, lastLoc);
                return { .declaration = std::move(result.declaration) };
            }

            MethodParsingContext context{
                .context = Context::CLASS,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseMethod(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::WEAK)) {
            ClassPropertyParsingContext context{
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseClassProperty(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::IDENTIFIER)) {
            ClassPropertyParsingContext context{
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseClassProperty(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::FUNC) && peek(1).getKind() == TokenKind::INIT) {
            ConstructorParsingContext context{
                .context = Context::CLASS,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseConstructor(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::FUNC) && peek(1).getKind() == TokenKind::OP) {
            OperatorParsingContext context{
                .context = Context::CLASS,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseOperator(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::FUNC)) {
            MethodParsingContext context{
                .context = Context::CLASS,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseMethod(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        throw SyntaxError("Expected class member", locate());
    }

    StructPropertyParsingResult ModuleParser::parseStructProperty(StructPropertyParsingContext context) {
        auto kind = ValueKind::INSTANCE_PROPERTY;
        std::unique_ptr<TypeAnnotationNode> type;
        std::unique_ptr<ExpressionNode> initializer;

        SourceLocation firstLoc = locate();

        if (match(TokenKind::STATIC)) {
            if (match(TokenKind::CONST_KEYWORD)) {
                kind = ValueKind::STATIC_CONST_PROPERTY;
            } else {
                kind = ValueKind::STATIC_PROPERTY;
            }
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        auto name = constructCurrentIdentifierNode();

        if (match(TokenKind::COLON)) {
            auto result = parseType();
            type = std::move(result.type);
        }

        if (consumeEqual()) {
            auto result = parseExpression();
            initializer = std::move(result.expression);
        }

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ValueDeclarationNode>(
            kind,
            Context::STRUCT,
            context.accessModifier,
            std::move(name),
            std::move(type),
            std::move(initializer),
            false,
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    ClassPropertyParsingResult ModuleParser::parseClassProperty(ClassPropertyParsingContext context) {
        auto kind = ValueKind::INSTANCE_PROPERTY;
        std::unique_ptr<TypeAnnotationNode> type;
        std::unique_ptr<ExpressionNode> initializer;

        SourceLocation firstLoc = locate();

        if (match(TokenKind::STATIC)) {
            if (match(TokenKind::CONST_KEYWORD)) {
                kind = ValueKind::STATIC_CONST_PROPERTY;
            } else {
                kind = ValueKind::STATIC_PROPERTY;
            }
        } else if (match(TokenKind::WEAK)) {
            kind = ValueKind::WEAK_PROPERTY;
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        auto name = constructCurrentIdentifierNode();

        if (match(TokenKind::COLON)) {
            auto result = parseType();
            type = std::move(result.type);
        }

        if (consumeEqual()) {
            auto result = parseExpression();
            initializer = std::move(result.expression);
        }

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ValueDeclarationNode>(
            kind,
            Context::CLASS,
            context.accessModifier,
            std::move(name),
            std::move(type),
            std::move(initializer),
            false,
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    MethodParsingResult ModuleParser::parseMethod(MethodParsingContext context) {
        auto receiverKind = FunctionReceiverKind::INSTANCE;
        bool includeOverrideKeyword = false;

        SourceLocation firstLoc = locate();

        if (match(TokenKind::STATIC)) {
            receiverKind = FunctionReceiverKind::STATIC;
        } else if (match(TokenKind::OVERRIDE)) {
            includeOverrideKeyword = true;
        }

        FunctionDeclarationParsingContext funcCtx{
            .kind = FunctionKind::FUNCTION,
            .context = context.context,
            .accessModifier = context.accessModifier,
            .receiverKind = receiverKind,
            .includeOverrideKeyword = includeOverrideKeyword,
            .metadataItems = std::move(context.metadataItems),
        };
        auto result = parseFunctionDeclaration(std::move(funcCtx));

        SourceLocation lastLoc = locate();

        result.declaration->resetLocation(firstLoc, lastLoc);
        return { .declaration = std::move(result.declaration) };
    }

    ConstructorParsingResult ModuleParser::parseConstructor(ConstructorParsingContext context) {
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::FUNC)) {
            throw SyntaxError("Expected 'func' keyword", locate());
        }

        if (!check(TokenKind::INIT)) {
            throw SyntaxError("Expected 'init' keyword", locate());
        }
        auto name = constructCurrentIdentifierNode();

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        if (!check(TokenKind::RIGHT_PARENTHESIS)) {
            auto result = parseParameterList();
            parameters = std::move(result.parameters);
        }

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        auto result = parseFunctionBody();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<FunctionDeclarationNode>(
            FunctionKind::CONSTRUCTOR,
            context.context,
            context.accessModifier,
            FunctionReceiverKind::INSTANCE,
            false,
            std::move(name),
            std::move(parameters),
            nullptr,
            std::move(result.body),
            std::vector<GenericParameterItem>{},
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    OperatorParsingResult ModuleParser::parseOperator(OperatorParsingContext context) {
        bool includeOverrideKeyword = false;

        SourceLocation firstLoc = locate();

        if (match(TokenKind::OVERRIDE)) {
            includeOverrideKeyword = true;
        }

        auto headerResult = parseOperatorHeader();
        auto bodyResult = parseFunctionBody();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<FunctionDeclarationNode>(
            FunctionKind::OPERATOR,
            context.context,
            context.accessModifier,
            FunctionReceiverKind::INSTANCE,
            includeOverrideKeyword,
            std::move(headerResult.name),
            std::move(headerResult.parameters),
            std::move(headerResult.returnType),
            std::move(bodyResult.body),
            std::vector<GenericParameterItem>{},
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    OperatorHeaderParsingResult ModuleParser::parseOperatorHeader() {
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;
        std::unique_ptr<TypeAnnotationNode> returnType;

        if (!match(TokenKind::FUNC)) {
            throw SyntaxError("Expected 'func' keyword", locate());
        }

        if (!match(TokenKind::OP)) {
            throw SyntaxError("Expected 'op' keyword", locate());
        }

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        auto result = parseParameterExpression();
        parameters = std::move(result.parameters);

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        if (match(TokenKind::ARROW)) {
            auto typeResult = parseType();
            returnType = std::move(typeResult.type);
        }

        return { .name = std::move(result.name), .parameters = std::move(parameters), .returnType = std::move(returnType) };
    }

    InterfaceBodyParsingResult ModuleParser::parseInterfaceBody() {
        std::vector<std::unique_ptr<FunctionDeclarationNode>> methods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

        if (!match(TokenKind::LEFT_BRACE)) {
            throw SyntaxError("Expected '{'", locate());
        }

        while (!check(TokenKind::RIGHT_BRACE)) {
            auto result = parseInterfaceMember();

            if (result.declaration->getKind() == FunctionKind::FUNCTION) {
                methods.emplace_back(std::move(result.declaration));
            } else {
                operators.emplace_back(std::move(result.declaration));
            }
        }

        if (!match(TokenKind::RIGHT_BRACE)) {
            throw SyntaxError("Expected '}'", locate());
        }

        return { .methods = std::move(methods), .operators = std::move(operators) };
    }

    InterfaceMemberParsingResult ModuleParser::parseInterfaceMember() {
        std::vector<MetadataItem> metadataItems;

        SourceLocation firstLoc = locate();

        if (check(TokenKind::METADATA)) {
            auto result = parseMetadata();
            metadataItems = std::move(result.metadataItems);
        }

        if (check(TokenKind::FUNC) && peek(1).getKind() == TokenKind::OP) {
            auto result = parseOperatorHeader();

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<FunctionDeclarationNode>(
                FunctionKind::OPERATOR,
                Context::INTERFACE,
                AccessModifier::PUBLIC,
                FunctionReceiverKind::INSTANCE,
                false,
                std::move(result.name),
                std::move(result.parameters),
                std::move(result.returnType),
                nullptr,
                std::vector<GenericParameterItem>{},
                firstLoc,
                lastLoc,
                std::move(metadataItems)
            );

            return { .declaration = std::move(node) };
        }

        if (check(TokenKind::FUNC)) {
            auto result = parseFunctionHeader();

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<FunctionDeclarationNode>(
                FunctionKind::FUNCTION,
                Context::INTERFACE,
                AccessModifier::PUBLIC,
                FunctionReceiverKind::INSTANCE,
                false,
                std::move(result.name),
                std::move(result.parameters),
                std::move(result.returnType),
                nullptr,
                std::move(result.genericParameters),
                firstLoc,
                lastLoc,
                std::move(metadataItems)
            );

            return { .declaration = std::move(node) };
        }

        throw SyntaxError("Expected interface member", locate());
    }

    EnumBodyParsingResult ModuleParser::parseEnumBody() {
        std::vector<std::unique_ptr<EnumMemberDeclarationNode>> members;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;
        std::vector<std::unique_ptr<ValueDeclarationNode>> staticProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;

        if (!match(TokenKind::LEFT_BRACE)) {
            throw SyntaxError("Expected '{'", locate());
        }

        while (!check(TokenKind::RIGHT_BRACE)) {
            auto result = parseEnumItem();

            if (auto decl = uniqueCast<EnumMemberDeclarationNode>(std::move(result.declaration))) {
                members.emplace_back(std::move(decl));
            } else if (auto decl = uniqueCast<ValueDeclarationNode>(std::move(result.declaration))) {
                staticProperties.emplace_back(std::move(decl));
            } else if (auto decl = uniqueCast<FunctionDeclarationNode>(std::move(result.declaration))) {
                auto kind = decl->getKind();
                auto receiverKind = decl->getReceiverKind();

                if (receiverKind == FunctionReceiverKind::STATIC) {
                    staticMethods.emplace_back(std::move(decl));
                } else if (kind == FunctionKind::OPERATOR) {
                    operators.emplace_back(std::move(decl));
                } else {
                    instanceMethods.emplace_back(std::move(decl));
                }
            }
        }

        if (!match(TokenKind::RIGHT_BRACE)) {
            throw SyntaxError("Expected '}'", locate());
        }

        return {
            .members = std::move(members),
            .instanceMethods = std::move(instanceMethods),
            .operators = std::move(operators),
            .staticProperties = std::move(staticProperties),
            .staticMethods = std::move(staticMethods),
        };
    }

    EnumItemParsingResult ModuleParser::parseEnumItem() {
        std::vector<MetadataItem> metadateItems;

        SourceLocation firstLoc = locate();

        if (check(TokenKind::METADATA)) {
            auto result = parseMetadata();
            metadateItems = std::move(result.metadataItems);
        }

        if (check(TokenKind::IDENTIFIER)) {
            EnumMemberParsingContext context{ .metadataItems = std::move(metadateItems) };
            auto result = parseEnumMember(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        NonEnumMemberItemParsingContext context{ .metadataItems = std::move(metadateItems) };
        auto result = parseNonEnumMemberItem(std::move(context));

        SourceLocation lastLoc = locate();

        result.declaration->resetLocation(firstLoc, lastLoc);
        return { .declaration = std::move(result.declaration) };
    }

    EnumMemberParsingResult ModuleParser::parseEnumMember(EnumMemberParsingContext context) {
        std::vector<std::unique_ptr<ValueDeclarationNode>> associatedValues;

        SourceLocation firstLoc = locate();

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        auto name = constructCurrentIdentifierNode();

        if (match(TokenKind::LEFT_PARENTHESIS)) {
            auto result = parseEnumAssociatedValueList();
            associatedValues = std::move(result.associatedValues);

            if (!match(TokenKind::RIGHT_PARENTHESIS)) {
                throw SyntaxError("Expected ')'", locate());
            }
        }

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<EnumMemberDeclarationNode>(std::move(name), std::move(associatedValues), firstLoc, lastLoc, std::move(context.metadataItems));

        return { .declaration = std::move(node) };
    }

    NonEnumMemberItemParsingResult ModuleParser::parseNonEnumMemberItem(NonEnumMemberItemParsingContext context) {
        auto accessModifier = AccessModifier::PUBLIC;

        SourceLocation firstLoc = locate();

        if (match(TokenKind::PRIVATE)) {
            accessModifier = AccessModifier::PRIVATE;
        } else {
            match(TokenKind::PUBLIC);
        }

        if (check(TokenKind::STATIC)) {
            if (peek(1).getKind() == TokenKind::FUNC) {
                MethodParsingContext methodCtx{
                    .context = Context::ENUM,
                    .accessModifier = accessModifier,
                    .metadataItems = std::move(context.metadataItems),
                };
                auto result = parseMethod(std::move(methodCtx));

                SourceLocation lastLoc = locate();

                result.declaration->resetLocation(firstLoc, lastLoc);
                return { .declaration = std::move(result.declaration) };
            }

            EnumPropertyParsingContext propertyCtx{
                .accessModifier = accessModifier,
                .metadataItems = std::move(context.metadataItems),
            };
            auto result = parseEnumProperty(std::move(propertyCtx));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::OVERRIDE)) {
            if (peek(1).getKind() == TokenKind::FUNC && peek(2).getKind() == TokenKind::OP) {
                OperatorParsingContext opCtx{
                    .context = Context::ENUM,
                    .accessModifier = accessModifier,
                    .metadataItems = std::move(context.metadataItems),
                };
                auto result = parseOperator(std::move(opCtx));

                SourceLocation lastLoc = locate();

                result.declaration->resetLocation(firstLoc, lastLoc);
                return { .declaration = std::move(result.declaration) };
            }

            MethodParsingContext methodCtx{
                .context = Context::ENUM,
                .accessModifier = accessModifier,
                .metadataItems = std::move(context.metadataItems),
            };
            auto result = parseMethod(std::move(methodCtx));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::FUNC) && peek(1).getKind() == TokenKind::OP) {
            OperatorParsingContext opCtx{
                .context = Context::ENUM,
                .accessModifier = accessModifier,
                .metadataItems = std::move(context.metadataItems),
            };
            auto result = parseOperator(std::move(opCtx));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::FUNC)) {
            MethodParsingContext methodCtx{
                .context = Context::ENUM,
                .accessModifier = accessModifier,
                .metadataItems = std::move(context.metadataItems),
            };
            auto result = parseMethod(std::move(methodCtx));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        throw SyntaxError("Expected enum member, property, method or operator", locate());
    }

    EnumAssociatedValueListParsingResult ModuleParser::parseEnumAssociatedValueList() {
        std::vector<std::unique_ptr<ValueDeclarationNode>> items;

        do {
            auto result = parseEnumAssociatedValue();
            items.emplace_back(std::move(result.declaration));
        } while (match(TokenKind::COMMA));

        return { .associatedValues = std::move(items) };
    }

    EnumAssociatedValueParsingResult ModuleParser::parseEnumAssociatedValue() {
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<TypeAnnotationNode> type;

        SourceLocation firstLoc = locate();

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected parameter name", locate());
        }
        name = constructCurrentIdentifierNode();

        if (!match(TokenKind::COLON)) {
            throw SyntaxError("Expected ':'", locate());
        }

        auto typeResult = parseType();
        type = std::move(typeResult.type);

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ValueDeclarationNode>(
            ValueKind::ENUM_ASSOCIATED_VALUE,
            Context::ENUM_MEMBER,
            AccessModifier::PUBLIC,
            std::move(name),
            std::move(type),
            nullptr,
            false,
            firstLoc,
            lastLoc,
            std::vector<MetadataItem>{}
        );

        return { .declaration = std::move(node) };
    }

    EnumPropertyParsingResult ModuleParser::parseEnumProperty(EnumPropertyParsingContext context) {
        std::unique_ptr<TypeAnnotationNode> type;
        auto valueKind = ValueKind::STATIC_PROPERTY;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::STATIC)) {
            throw SyntaxError("Expected 'static' keyword", locate());
        }

        if (match(TokenKind::CONST_KEYWORD)) {
            valueKind = ValueKind::STATIC_CONST_PROPERTY;
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        auto name = constructCurrentIdentifierNode();

        if (match(TokenKind::COLON)) {
            auto result = parseType();
            type = std::move(result.type);
        }

        if (!consumeEqual()) {
            throw SyntaxError("Expected '='", locate());
        }

        auto result = parseExpression();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ValueDeclarationNode>(
            valueKind,
            Context::ENUM,
            context.accessModifier,
            std::move(name),
            std::move(type),
            std::move(result.expression),
            false,
            firstLoc,
            lastLoc,
            std::move(context.metadataItems)
        );

        return { .declaration = std::move(node) };
    }

    OpaqueBodyParsingResult ModuleParser::parseOpaqueBody() {
        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;

        if (!match(TokenKind::LEFT_BRACE)) {
            throw SyntaxError("Expected '{'", locate());
        }

        while (!check(TokenKind::RIGHT_BRACE)) {
            auto result = parseOpaqueMember();

            if (result.declaration->getKind() == FunctionKind::OPERATOR) {
                operators.emplace_back(std::move(result.declaration));
            } else if (result.declaration->getReceiverKind() == FunctionReceiverKind::STATIC) {
                staticMethods.emplace_back(std::move(result.declaration));
            } else {
                instanceMethods.emplace_back(std::move(result.declaration));
            }
        }

        if (!match(TokenKind::RIGHT_BRACE)) {
            throw SyntaxError("Expected '}'", locate());
        }

        return { .instanceMethods = std::move(instanceMethods), .operators = std::move(operators), .staticMethods = std::move(staticMethods) };
    }

    OpaqueMemberParsingResult ModuleParser::parseOpaqueMember() {
        std::vector<MetadataItem> metadataItems;
        auto accessModifier = AccessModifier::PUBLIC;

        SourceLocation firstLoc = locate();

        if (check(TokenKind::METADATA)) {
            auto result = parseMetadata();
            metadataItems = std::move(result.metadataItems);
        }

        if (match(TokenKind::PRIVATE)) {
            accessModifier = AccessModifier::PRIVATE;
        } else if (match(TokenKind::PROTECTED)) {
            accessModifier = AccessModifier::PROTECTED;
        } else {
            match(TokenKind::PUBLIC);
        }

        if (check(TokenKind::STATIC)) {
            MethodParsingContext context{
                .context = Context::OPAQUE,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseMethod(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::OVERRIDE)) {
            if (peek(1).getKind() == TokenKind::FUNC && peek(2).getKind() == TokenKind::OP) {
                OperatorParsingContext context{
                    .context = Context::OPAQUE,
                    .accessModifier = accessModifier,
                    .metadataItems = std::move(metadataItems),
                };
                auto result = parseOperator(std::move(context));

                SourceLocation lastLoc = locate();

                result.declaration->resetLocation(firstLoc, lastLoc);
                return { .declaration = std::move(result.declaration) };
            }

            if (peek(1).getKind() == TokenKind::FUNC) {
                MethodParsingContext context{
                    .context = Context::OPAQUE,
                    .accessModifier = accessModifier,
                    .metadataItems = std::move(metadataItems),
                };
                auto result = parseMethod(std::move(context));

                SourceLocation lastLoc = locate();

                result.declaration->resetLocation(firstLoc, lastLoc);
                return { .declaration = std::move(result.declaration) };
            }

            throw SyntaxError("Expected method or operator", peek(1).locate());
        }

        if (check(TokenKind::FUNC) && peek(1).getKind() == TokenKind::OP) {
            OperatorParsingContext context{
                .context = Context::OPAQUE,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseOperator(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        if (check(TokenKind::FUNC)) {
            MethodParsingContext context{
                .context = Context::OPAQUE,
                .accessModifier = accessModifier,
                .metadataItems = std::move(metadataItems),
            };
            auto result = parseMethod(std::move(context));

            SourceLocation lastLoc = locate();

            result.declaration->resetLocation(firstLoc, lastLoc);
            return { .declaration = std::move(result.declaration) };
        }

        throw SyntaxError("Expected opaque member", locate());
    }

    ParameterExpressionParsingResult ModuleParser::parseParameterExpression() {
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;

        if (checkAny(unaryParameterExpressionOperators)) {
            auto result = parseUnaryParameterExpression();
            return { .name = std::move(result.name), .parameters = std::move(parameters) };
        }

        if (check(TokenKind::THIS) && peek(1).getKind() == TokenKind::LEFT_PARENTHESIS) {
            auto result = parseFunctionCallParameterExpression();
            return { .name = std::move(result.name), .parameters = std::move(result.parameters) };
        }

        if (check(TokenKind::THIS) && peek(1).getKind() == TokenKind::LEFT_BRACKET) {
            auto result = parseSubscriptParameterExpression();
            parameters.emplace_back(std::move(result.indexParameter));

            if (result.valueParameter) {
                parameters.emplace_back(std::move(result.valueParameter));
            }

            return { .name = std::move(result.name), .parameters = std::move(parameters) };
        }

        if (checkAny(primitiveTypes)) {
            auto result = parseConversionParameterExpression();
            return { .name = std::move(result.name), .parameters = std::move(parameters) };
        }

        if (check(TokenKind::THIS) || check(TokenKind::IDENTIFIER)) {
            auto result = parseBinaryParameterExpression();
            parameters.emplace_back(std::move(result.parameter));

            return { .name = std::move(result.name), .parameters = std::move(parameters) };
        }

        throw SyntaxError("Expected parameter expression", locate());
    }

    UnaryParameterExpressionParsingResult ModuleParser::parseUnaryParameterExpression() {
        if (!checkAny(unaryParameterExpressionOperators)) {
            throw SyntaxError("Expected '+', '-' or '~'", locate());
        }

        SourceLocation firstLoc = locate();
        std::string nameValue = std::string(std::ranges::find(unaryOverloadNames, peek().getKind(), &std::pair<TokenKind, std::string_view>::first)->second);
        advance();
        SourceLocation lastLoc = locate();

        auto name = std::make_unique<IdentifierNode>(std::move(nameValue), firstLoc, lastLoc);

        if (!match(TokenKind::THIS)) {
            throw SyntaxError("Expected 'this' keyword", locate());
        }

        return { .name = std::move(name) };
    }

    BinaryParameterExpressionParsingResult ModuleParser::parseBinaryParameterExpression() {
        if (match(TokenKind::THIS)) {
            if (!checkAny(reversibleBinaryOperators) && !checkAny(nonReversibleBinaryOperators)) {
                throw SyntaxError("Expected binary overloadable operator", locate());
            }

            SourceLocation firstLoc = locate();
            std::string nameValue = std::string(std::ranges::find(binaryOverloadNames, peek().getKind(), &std::pair<TokenKind, std::string_view>::first)->second);
            advance();
            SourceLocation lastLoc = locate();

            auto name = std::make_unique<IdentifierNode>(std::move(nameValue), firstLoc, lastLoc);
            auto result = parseOperatorParameter();

            return { .name = std::move(name), .parameter = std::move(result.declaration) };
        }

        auto result = parseOperatorParameter();

        if (!checkAny(reversibleBinaryOperators)) {
            throw SyntaxError("Expected reversible binary operator", locate());
        }

        SourceLocation firstLoc = locate();
        std::string nameValue = std::string(std::ranges::find(reversedBinaryOverloadNames, peek().getKind(), &std::pair<TokenKind, std::string_view>::first)->second);
        advance();
        SourceLocation lastLoc = locate();

        auto name = std::make_unique<IdentifierNode>(std::move(nameValue), firstLoc, lastLoc);

        if (!match(TokenKind::THIS)) {
            throw SyntaxError("Expected 'this' keyword", locate());
        }

        return { .name = std::move(name), .parameter = std::move(result.declaration) };
    }

    FunctionCallParameterExpressionParsingResult ModuleParser::parseFunctionCallParameterExpression() {
        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;

        if (!match(TokenKind::THIS)) {
            throw SyntaxError("Expected 'this' keyword", locate());
        }

        if (!check(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        SourceLocation firstLoc = locate();
        advance();
        SourceLocation lastLoc = locate();

        auto name = std::make_unique<IdentifierNode>("call", firstLoc, lastLoc);

        if (!check(TokenKind::RIGHT_PARENTHESIS)) {
            auto result = parseParameterList();
            parameters = std::move(result.parameters);
        }

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        return { .name = std::move(name), .parameters = std::move(parameters) };
    }

    SubscriptParameterExpressionParsingResult ModuleParser::parseSubscriptParameterExpression() {
        std::unique_ptr<ValueDeclarationNode> valueParameter;

        if (!match(TokenKind::THIS)) {
            throw SyntaxError("Expected 'this' keyword", locate());
        }

        if (!check(TokenKind::LEFT_BRACKET)) {
            throw SyntaxError("Expected '['", locate());
        }

        SourceLocation firstLoc = locate();
        advance();
        SourceLocation lastLoc = locate();

        auto name = std::make_unique<IdentifierNode>("idx", firstLoc, lastLoc);
        auto indexResult = parseOperatorParameter();

        if (!match(TokenKind::RIGHT_BRACKET)) {
            throw SyntaxError("Expected ']'", locate());
        }

        if (match(TokenKind::EQUAL)) {
            auto valueResult = parseOperatorParameter();
            valueParameter = std::move(valueResult.declaration);
        }

        return { .name = std::move(name), .indexParameter = std::move(indexResult.declaration), .valueParameter = std::move(valueParameter) };
    }

    ConversionParameterExpressionParsingResult ModuleParser::parseConversionParameterExpression() {
        if (!checkAny(primitiveTypes)) {
            throw SyntaxError("Expected primitive type", locate());
        }

        SourceLocation firstLoc = locate();
        std::string nameValue = std::string(peek().getValue());
        advance();
        SourceLocation lastLoc = locate();

        auto name = std::make_unique<IdentifierNode>(std::move(nameValue), firstLoc, lastLoc);

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        if (!match(TokenKind::THIS)) {
            throw SyntaxError("Expected 'this' keyword", locate());
        }

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        return { .name = std::move(name) };
    }

    OperatorParameterParsingResult ModuleParser::parseOperatorParameter() {
        std::unique_ptr<IdentifierNode> name;
        std::unique_ptr<TypeAnnotationNode> type;

        SourceLocation firstLoc = locate();

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        name = constructCurrentIdentifierNode();

        if (!match(TokenKind::COLON)) {
            throw SyntaxError("Expected ':'", locate());
        }

        auto typeResult = parseType();
        type = std::move(typeResult.type);

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ValueDeclarationNode>(
            ValueKind::PARAMETER,
            Context::FUNCTION,
            AccessModifier::PUBLIC,
            std::move(name),
            std::move(type),
            nullptr,
            false,
            firstLoc,
            lastLoc,
            std::vector<MetadataItem>{}
        );

        return { .declaration = std::move(node) };
    }

    ExpressionParsingResult ModuleParser::parseExpression(ExpressionParsingContext context) {
        auto result = parseConditionalExpression(context);

        return { .expression = std::move(result.expression) };
    }

    ConditionalExpressionParsingResult ModuleParser::parseConditionalExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseNullishCoalescingExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        if (match(TokenKind::QUESTION)) {
            auto middleResult = parseExpression();
            auto middleExpr = std::move(middleResult.expression);

            if (!match(TokenKind::COLON)) {
                throw SyntaxError("Expected ':'", locate());
            }

            auto rightResult = parseExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<ConditionalExpressionNode>(std::move(leftExpr), std::move(middleExpr), std::move(rightExpr), firstLoc, lastLoc);

            return { .expression = std::move(node) };
        }

        return { .expression = std::move(leftExpr) };
    }

    NullishCoalescingExpressionParsingResult ModuleParser::parseNullishCoalescingExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseLogicalOrExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        if (match(TokenKind::DOUBLE_QUESTION)) {
            auto rightResult = parseNullishCoalescingExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<BinaryExpressionNode>(BinaryExpressionKind::NULLISH_COALESCING, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);

            return { .expression = std::move(node) };
        }

        return { .expression = std::move(leftExpr) };
    }

    LogicalOrExpressionParsingResult ModuleParser::parseLogicalOrExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseLogicalAndExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        while (match(TokenKind::DOUBLE_PIPE)) {
            auto rightResult = parseLogicalAndExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            leftExpr = std::make_unique<BinaryExpressionNode>(BinaryExpressionKind::LOGICAL_OR, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);
        }

        return { .expression = std::move(leftExpr) };
    }

    LogicalAndExpressionParsingResult ModuleParser::parseLogicalAndExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseBitwiseOrExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        while (match(TokenKind::DOUBLE_AMPERSAND)) {
            auto rightResult = parseBitwiseOrExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            leftExpr = std::make_unique<BinaryExpressionNode>(BinaryExpressionKind::LOGICAL_AND, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);
        }

        return { .expression = std::move(leftExpr) };
    }

    BitwiseOrExpressionParsingResult ModuleParser::parseBitwiseOrExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseBitwiseXorExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        while (match(TokenKind::PIPE)) {
            auto rightResult = parseBitwiseXorExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            leftExpr = std::make_unique<BinaryExpressionNode>(BinaryExpressionKind::BITWISE_OR, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);
        }

        return { .expression = std::move(leftExpr) };
    }

    BitwiseXorExpressionParsingResult ModuleParser::parseBitwiseXorExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseBitwiseAndExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        while (match(TokenKind::CARET)) {
            auto rightResult = parseBitwiseAndExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            leftExpr = std::make_unique<BinaryExpressionNode>(BinaryExpressionKind::BITWISE_XOR, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);
        }

        return { .expression = std::move(leftExpr) };
    }

    BitwiseAndExpressionParsingResult ModuleParser::parseBitwiseAndExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseEqualityExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        while (match(TokenKind::AMPERSAND)) {
            auto rightResult = parseEqualityExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            leftExpr = std::make_unique<BinaryExpressionNode>(BinaryExpressionKind::BITWISE_AND, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);
        }

        return { .expression = std::move(leftExpr) };
    }

    EqualityExpressionParsingResult ModuleParser::parseEqualityExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseInstanceofExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        if (checkAny(equalityOperators)) {
            BinaryExpressionKind operatorKind = std::ranges::find(equalityExpressionKinds, peek().getKind(), &std::pair<TokenKind, BinaryExpressionKind>::first)->second;
            advance();
            auto rightResult = parseInstanceofExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<BinaryExpressionNode>(operatorKind, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);

            return { .expression = std::move(node) };
        }

        return { .expression = std::move(leftExpr) };
    }

    InstanceofExpressionParsingResult ModuleParser::parseInstanceofExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto operandResult = parseRelationalExpression(context);
        auto operand = std::move(operandResult.expression);

        if (match(TokenKind::INSTANCEOF)) {
            auto typeResult = parseType();
            auto type = std::move(typeResult.type);

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<InstanceofExpressionNode>(std::move(operand), std::move(type), firstLoc, lastLoc);

            return { .expression = std::move(node) };
        }

        return { .expression = std::move(operand) };
    }

    RelationalExpressionParsingResult ModuleParser::parseRelationalExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseRangeExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        if (checkAny(relationalOperators)) {
            BinaryExpressionKind operatorKind = std::ranges::find(relationalExpressionKinds, peek().getKind(), &std::pair<TokenKind, BinaryExpressionKind>::first)->second;
            advance();
            auto rightResult = parseRangeExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<BinaryExpressionNode>(operatorKind, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);

            return { .expression = std::move(node) };
        }

        return { .expression = std::move(leftExpr) };
    }

    RangeExpressionParsingResult ModuleParser::parseRangeExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        if (match(TokenKind::DOUBLE_DOT)) {
            auto endResult = parseShiftExpression(context);
            auto endExpr = std::move(endResult.expression);

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<RangeExpressionNode>(nullptr, std::move(endExpr), firstLoc, lastLoc);

            return { .expression = std::move(node) };
        }

        auto startResult = parseShiftExpression(context);
        auto startExpr = std::move(startResult.expression);

        if (match(TokenKind::DOUBLE_DOT)) {
            if (!endsWithNewlineOrEof() && checkAny(expressionStarters)) {
                auto endResult = parseShiftExpression(context);
                auto endExpr = std::move(endResult.expression);

                SourceLocation lastLoc = locate();

                auto node = std::make_unique<RangeExpressionNode>(std::move(startExpr), std::move(endExpr), firstLoc, lastLoc);

                return { .expression = std::move(node) };
            }

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<RangeExpressionNode>(std::move(startExpr), nullptr, firstLoc, lastLoc);

            return { .expression = std::move(node) };
        }

        return { .expression = std::move(startExpr) };
    }

    ShiftExpressionParsingResult ModuleParser::parseShiftExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseAdditiveExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        while (checkAny(shiftOperators)) {
            BinaryExpressionKind operatorKind = std::ranges::find(shiftExpressionKinds, peek().getKind(), &std::pair<TokenKind, BinaryExpressionKind>::first)->second;
            advance();
            auto rightResult = parseAdditiveExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            leftExpr = std::make_unique<BinaryExpressionNode>(operatorKind, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);
        }

        return { .expression = std::move(leftExpr) };
    }

    AdditiveExpressionParsingResult ModuleParser::parseAdditiveExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseMultiplicativeExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        while (checkAny(additiveOperators)) {
            BinaryExpressionKind operatorKind = std::ranges::find(additiveExpressionKinds, peek().getKind(), &std::pair<TokenKind, BinaryExpressionKind>::first)->second;
            advance();
            auto rightResult = parseMultiplicativeExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            leftExpr = std::make_unique<BinaryExpressionNode>(operatorKind, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);
        }

        return { .expression = std::move(leftExpr) };
    }

    MultiplicativeExpressionParsingResult ModuleParser::parseMultiplicativeExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parseUnaryExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        while (checkAny(multiplicativeOperators)) {
            BinaryExpressionKind operatorKind = std::ranges::find(multiplicativeExpressionKinds, peek().getKind(), &std::pair<TokenKind, BinaryExpressionKind>::first)->second;
            advance();
            auto rightResult = parseUnaryExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            leftExpr = std::make_unique<BinaryExpressionNode>(operatorKind, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);
        }

        return { .expression = std::move(leftExpr) };
    }

    UnaryExpressionParsingResult ModuleParser::parseUnaryExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        if (checkAny(unaryOperators)) {
            UnaryExpressionKind operatorKind = std::ranges::find(unaryExpressionKinds, peek().getKind(), &std::pair<TokenKind, UnaryExpressionKind>::first)->second;
            advance();
            auto operandResult = parseExponentialExpression(context);
            auto operand = std::move(operandResult.expression);

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<UnaryExpressionNode>(operatorKind, std::move(operand), firstLoc, lastLoc);

            return { .expression = std::move(node) };
        }

        auto result = parseExponentialExpression(context);
        auto expr = std::move(result.expression);

        return { .expression = std::move(expr) };
    }

    ExponentialExpressionParsingResult ModuleParser::parseExponentialExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto leftResult = parsePostfixExpression(context);
        auto leftExpr = std::move(leftResult.expression);

        if (match(TokenKind::DOUBLE_ASTERISK)) {
            auto rightResult = parseUnaryExpression(context);
            auto rightExpr = std::move(rightResult.expression);

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<BinaryExpressionNode>(BinaryExpressionKind::EXPONENT, std::move(leftExpr), std::move(rightExpr), firstLoc, lastLoc);

            return { .expression = std::move(node) };
        }

        return { .expression = std::move(leftExpr) };
    }

    PostfixExpressionParsingResult ModuleParser::parsePostfixExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        auto firstResult = parsePrimaryExpression(context);
        auto firstExpr = std::move(firstResult.expression);

        while (checkAny(postfixOperators)) {
            if (check(TokenKind::DOT)) {
                auto followResult = parseMemberAccessPostfix(context);
                auto followExpr = std::move(followResult.expression);

                SourceLocation lastLoc = locate();
                firstExpr = std::make_unique<MemberAccessExpressionNode>(MemberAccessKind::MEMBER_ACCESS, std::move(firstExpr), std::move(followExpr), firstLoc, lastLoc);
            } else if (check(TokenKind::QUESTION_DOT)) {
                auto followResult = parseOptionalChainPostfix(context);
                auto followExpr = std::move(followResult.expression);

                SourceLocation lastLoc = locate();
                firstExpr = std::make_unique<MemberAccessExpressionNode>(MemberAccessKind::OPTIONAL_MEMBER_ACCESS, std::move(firstExpr), std::move(followExpr), firstLoc, lastLoc);
            } else if (endsWithNewlineOrEof()) { // '(' and '[' can't cross lines
                break;
            } else if (check(TokenKind::LEFT_PARENTHESIS)) {
                auto followResult = parseFunctionCallPostfix();
                auto args = std::move(followResult.arguments);

                SourceLocation lastLoc = locate();
                firstExpr = std::make_unique<FunctionCallExpressionNode>(std::move(firstExpr), std::move(args), firstLoc, lastLoc);
            } else if (check(TokenKind::LEFT_BRACKET)) {
                auto followResult = parseSubscriptPostfix();
                auto index = std::move(followResult.expression);

                SourceLocation lastLoc = locate();
                firstExpr = std::make_unique<SubscriptExpressionNode>(std::move(firstExpr), std::move(index), firstLoc, lastLoc);
            }
        }

        return { .expression = std::move(firstExpr) };
    }

    PrimaryExpressionParsingResult ModuleParser::parsePrimaryExpression(ExpressionParsingContext context) {
        SourceLocation firstLoc = locate();

        if (match(TokenKind::LEFT_PARENTHESIS)) {
            auto result = parseExpression();

            if (!match(TokenKind::RIGHT_PARENTHESIS)) {
                throw SyntaxError("Expected ')'", locate());
            }

            SourceLocation lastLoc = locate();
            result.expression->resetLocation(firstLoc, lastLoc);

            return { .expression = std::move(result.expression) };
        }

        if (checkAny(literalStarters)) {
            auto result = parseLiteral();

            return { .expression = std::move(result.expression) };
        }

        if (checkAny(primitiveTypes)) {
            auto result = parsePrimitiveType();

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<KeywordExpressionNode>(static_cast<ExpressionKeyword>(result.typeKind), firstLoc, lastLoc);

            return { .expression = std::move(node) };
        }

        if (checkAny(keywordExpressionStarters)) {
            auto keyword = std::ranges::find(expressionKeywordMap, peek().getKind(), &std::pair<TokenKind, ExpressionKeyword>::first)->second;
            advance();

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<KeywordExpressionNode>(keyword, firstLoc, lastLoc);

            return { .expression = std::move(node) };
        }

        auto result = parseGenericExpression(context);

        return { .expression = std::move(result.expression) };
    }

    GenericExpressionParsingResult ModuleParser::parseGenericExpression(ExpressionParsingContext context) {
        std::vector<std::unique_ptr<TypeAnnotationNode>> genericArguments;
        bool commaSeparated = false;
        SourceLocation firstLoc = locate();

        auto result = parseIdentifierExpression();
        std::size_t checkpoint = offset;

        if (!match(TokenKind::LEFT_ANGLE)) {
            return { .expression = std::move(result.expression) };
        }

        try {
            auto result = parseTypeList();
            commaSeparated = result.commaSeparated;
            genericArguments = std::move(result.types);

            if (!consumeRightAngle()) {
                throw SyntaxError("Expected '>'", locate());
            }
        } catch (const SyntaxError& error) {
            restore(checkpoint);
            return { .expression = std::move(result.expression) };
        }

        if (consumedRightAngles != 0) {
            restore(checkpoint);
            return { .expression = std::move(result.expression) };
        }

        bool crossesLine = endsWithNewlineOrEof() && (check(TokenKind::LEFT_PARENTHESIS) || check(TokenKind::LEFT_BRACKET));
        bool canFollowIdentifier = checkAny(identifierFollowers) && !crossesLine;

        if (!commaSeparated || !context.allowCommaAsSeparator || canFollowIdentifier || !checkAny(expressionStarters)) {
            SourceLocation lastLoc = locate();

            auto node = std::make_unique<GenericExpressionNode>(std::move(result.expression), std::move(genericArguments), firstLoc, lastLoc);
            return { .expression = std::move(node) };
        }

        restore(checkpoint);
        return { .expression = std::move(result.expression) };
    }

    IdentifierExpressionParsingResult ModuleParser::parseIdentifierExpression() {
        SourceLocation firstLoc = locate();

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        auto name = constructCurrentIdentifierNode();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<IdentifierExpressionNode>(std::move(name), firstLoc, lastLoc);
        return { .expression = std::move(node) };
    }

    MemberAccessPostfixParsingResult ModuleParser::parseMemberAccessPostfix(ExpressionParsingContext context) {
        if (!match(TokenKind::DOT)) {
            throw SyntaxError("Expected '.'", locate());
        }

        auto result = parseGenericExpression(context);
        return { .expression = std::move(result.expression) };
    }

    OptionalChainPostfixParsingResult ModuleParser::parseOptionalChainPostfix(ExpressionParsingContext context) {
        if (!match(TokenKind::QUESTION_DOT)) {
            throw SyntaxError("Expected '?.'", locate());
        }

        auto result = parseGenericExpression(context);
        return { .expression = std::move(result.expression) };
    }

    FunctionCallPostfixParsingResult ModuleParser::parseFunctionCallPostfix() {
        std::vector<std::unique_ptr<ExpressionNode>> args;

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        if (!check(TokenKind::RIGHT_PARENTHESIS)) {
            auto result = parseArgumentList();
            args = std::move(result.arguments);
        }

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        return { .arguments = std::move(args) };
    }

    SubscriptPostfixParsingResult ModuleParser::parseSubscriptPostfix() {
        if (!match(TokenKind::LEFT_BRACKET)) {
            throw SyntaxError("Expected '['", locate());
        }

        auto result = parseExpression();

        if (!match(TokenKind::RIGHT_BRACKET)) {
            throw SyntaxError("Expected ']'", locate());
        }

        return { .expression = std::move(result.expression) };
    }

    ArgumentListParsingResult ModuleParser::parseArgumentList() {
        std::vector<std::unique_ptr<ExpressionNode>> args;

        do {
            auto result = parseExpression({ .allowCommaAsSeparator = true });
            args.emplace_back(std::move(result.expression));
        } while (match(TokenKind::COMMA));

        return { .arguments = std::move(args) };
    }

    LiteralParsingResult ModuleParser::parseLiteral() {
        SourceLocation firstLoc = locate();

        if (check(TokenKind::NUMBER)) {
            std::string literal = std::string(peek().getValue());
            advance();

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<NumberLiteralExpressionNode>(std::move(literal), firstLoc, lastLoc);
            return { .expression = std::move(node) };
        }

        if (check(TokenKind::STRING) || check(TokenKind::INTERPOLATION_START)) {
            auto result = parseString();
            return { .expression = std::move(result.expression) };
        }

        if (check(TokenKind::TRUE_LITERAL) || check(TokenKind::FALSE_LITERAL)) {
            bool value = check(TokenKind::TRUE_LITERAL);
            advance();

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<BooleanLiteralExpressionNode>(value, firstLoc, lastLoc);
            return { .expression = std::move(node) };
        }

        if (check(TokenKind::LEFT_BRACKET)) {
            auto result = parseListLiteral();
            return { .expression = std::move(result.expression) };
        }

        if (check(TokenKind::LEFT_BRACE)) {
            auto result = parseDictLiteral();
            return { .expression = std::move(result.expression) };
        }

        if (check(TokenKind::SELECTOR_PREFIX)) {
            auto result = parseSelector();
            return { .expression = std::move(result.expression) };
        }

        throw SyntaxError("Expected literal", locate());
    }

    StringParsingResult ModuleParser::parseString() {
        SourceLocation firstLoc = locate();
        std::vector<std::variant<std::string, std::unique_ptr<ExpressionNode>>> parts;

        do {
            if (check(TokenKind::INTERPOLATION_START)) {
                auto result = parseInterpolation();
                auto expr = std::move(result.expression);
                parts.emplace_back(std::move(expr));
                continue;
            }

            if (!check(TokenKind::STRING)) {
                throw SyntaxError("Expected string literal", locate());
            }
            parts.emplace_back(std::string(peek().getValue()));
            advance();
        } while (check(TokenKind::STRING) || check(TokenKind::INTERPOLATION_START));

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<StringLiteralExpressionNode>(std::move(parts), firstLoc, lastLoc);

        return { .expression = std::move(node) };
    }

    ListLiteralParsingResult ModuleParser::parseListLiteral() {
        std::vector<std::unique_ptr<ExpressionNode>> elements;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::LEFT_BRACKET)) {
            throw SyntaxError("Expected '['", locate());
        }

        if (!check(TokenKind::RIGHT_BRACKET)) {
            do {
                auto result = parseExpression({ .allowCommaAsSeparator = true });
                elements.emplace_back(std::move(result.expression));
            } while (match(TokenKind::COMMA));
        }

        if (!match(TokenKind::RIGHT_BRACKET)) {
            throw SyntaxError("Expected ']'", locate());
        }

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ListLiteralExpressionNode>(std::move(elements), firstLoc, lastLoc);
        return { .expression = std::move(node) };
    }

    DictLiteralParsingResult ModuleParser::parseDictLiteral() {
        std::vector<DictEntryItem> entries;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::LEFT_BRACE)) {
            throw SyntaxError("Expected '{'", locate());
        }

        if (!check(TokenKind::RIGHT_BRACE)) {
            do {
                auto entryResult = parseDictEntry();
                entries.emplace_back(std::move(entryResult.key), std::move(entryResult.value));
            } while (match(TokenKind::COMMA));
        }

        if (!match(TokenKind::RIGHT_BRACE)) {
            throw SyntaxError("Expected '}'", locate());
        }

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<DictLiteralExpressionNode>(std::move(entries), firstLoc, lastLoc);
        return DictLiteralParsingResult{ .expression = std::move(node) };
    }

    SelectorParsingResult ModuleParser::parseSelector() {
        std::vector<SelectorArgumentItem> arguments;

        SourceLocation firstLoc = locate();

        if (!check(TokenKind::SELECTOR_PREFIX)) {
            throw SyntaxError("Expected selector prefix", locate());
        }
        auto kind = std::ranges::find(selectorKindMap, peek().getValue(), &std::pair<std::string_view, SelectorKind>::first)->second;
        advance();

        if (match(TokenKind::LEFT_BRACKET)) {
            auto argumentListResult = parseSelectorArgumentList();
            arguments = std::move(argumentListResult.arguments);

            if (!match(TokenKind::RIGHT_BRACKET)) {
                throw SyntaxError("Expected ']'", locate());
            }
        }

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<SelectorLiteralExpressionNode>(kind, std::move(arguments), firstLoc, lastLoc);
        return SelectorParsingResult{ .expression = std::move(node) };
    }

    InterpolationParsingResult ModuleParser::parseInterpolation() {
        if (!match(TokenKind::INTERPOLATION_START)) {
            throw SyntaxError("Expected '$('", locate());
        }

        auto expressionResult = parseExpression();

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        return { .expression = std::move(expressionResult.expression) };
    }

    DictEntryParsingResult ModuleParser::parseDictEntry() {
        std::string key;

        if (!check(TokenKind::STRING) && !checkGeneralizedIdentifier()) {
            throw SyntaxError("Expected string literal or generalized identifier", locate());
        }
        key = std::string(peek().getValue());
        advance();

        if (!match(TokenKind::COLON)) {
            throw SyntaxError("Expected ':'", locate());
        }

        auto valueResult = parseExpression({ .allowCommaAsSeparator = true });

        return { .key = std::move(key), .value = std::move(valueResult.expression) };
    }

    SelectorArgumentListParsingResult ModuleParser::parseSelectorArgumentList() {
        std::vector<SelectorArgumentItem> arguments;

        do {
            auto result = parseSelectorArgument();
            arguments.emplace_back(std::move(result.argument));
        } while (match(TokenKind::COMMA));

        return { .arguments = std::move(arguments) };
    }

    SelectorArgumentParsingResult ModuleParser::parseSelectorArgument() {
        std::string key;
        bool negated = false;

        if (!checkGeneralizedIdentifier()) {
            throw SyntaxError("Expected generalized identifier", locate());
        }
        key = peek().getValue();
        advance();

        if (!match(TokenKind::EQUAL)) {
            throw SyntaxError("Expected '='", locate());
        }

        if (match(TokenKind::EXCLAMATION)) {
            negated = true;
        }

        auto result = parseExpression({ .allowCommaAsSeparator = true });

        SelectorArgumentItem item{ .key = std::move(key), .value = std::move(result.expression), .negated = negated };
        return { .argument = std::move(item) };
    }

    StatementParsingResult ModuleParser::parseStatement(StatementParsingContext context) {
        std::unique_ptr<StatementNode> node;

        SourceLocation firstLoc = locate();

        if (check(TokenKind::LEFT_BRACE) || check(TokenKind::METADATA)) {
            auto result = parseBlockStatement();
            node = std::move(result.statement);
        } else if (match(TokenKind::TRY)) {
            auto result = parseExpression();

            SourceLocation lastLoc = locate();
            node = std::make_unique<ExpressionStatementNode>(std::move(result.expression), true, firstLoc, lastLoc);
        } else if (checkAny(expressionStarters)) {
            auto result = parseExpression();

            if (checkAny(assignmentOperators)) {
                auto kind = std::ranges::find(assignmentOperatorMap, peek().getKind(), &std::pair<TokenKind, AssignmentKind>::first)->second;
                if (checkAny(rightAnglesWithEqual) && consumedRightAngles == peek().getValue().size() - 1) kind = AssignmentKind::ASSIGNMENT;
                advance();

                bool includeTryKeyword = match(TokenKind::TRY);
                auto rightResult = parseExpression();

                SourceLocation lastLoc = locate();
                node = std::make_unique<AssignmentStatementNode>(kind, std::move(result.expression), std::move(rightResult.expression), includeTryKeyword, firstLoc, lastLoc);
            } else {
                SourceLocation lastLoc = locate();
                node = std::make_unique<ExpressionStatementNode>(std::move(result.expression), false, firstLoc, lastLoc);
            }
        } else if (check(TokenKind::LET)) {
            auto result = parseVariableDeclarationStatement();
            node = std::move(result.statement);
        } else if (check(TokenKind::CONST_KEYWORD)) {
            auto result = parseConstantDeclarationStatement();
            node = std::move(result.statement);
        } else if (checkAny(controlFlowStarters)) {
            auto result = parseControlFlowStatement(context);
            node = std::move(result.statement);
        } else if (check(TokenKind::COMMAND)) {
            auto result = parseCommandStatement();
            node = std::move(result.statement);
        } else {
            throw SyntaxError("Expected statement", locate());
        }

        if (!stmtEnd(context)) {
            throw SyntaxError("Expected newline", locate());
        }

        return { .statement = std::move(node) };
    }

    VariableDeclarationStatementParsingResult ModuleParser::parseVariableDeclarationStatement() {
        SourceLocation firstLoc = locate();

        auto primaryResult = parseLetPrimary();

        if (!consumeEqual()) {
            throw SyntaxError("Expected '='", locate());
        }

        bool includeTryKeyword = match(TokenKind::TRY);
        auto initializerResult = parseExpression();

        SourceLocation lastLoc = locate();

        auto decl = std::make_unique<ValueDeclarationNode>(
            ValueKind::VARIABLE,
            Context::BLOCK,
            AccessModifier::PRIVATE,
            std::move(primaryResult.name),
            std::move(primaryResult.type),
            std::move(initializerResult.expression),
            includeTryKeyword,
            firstLoc,
            lastLoc,
            std::vector<MetadataItem>{}
        );

        auto stmt = std::make_unique<ValueDeclarationStatementNode>(std::move(decl), firstLoc, lastLoc);
        return { .statement = std::move(stmt) };
    }

    ConstantDeclarationStatementParsingResult ModuleParser::parseConstantDeclarationStatement() {
        SourceLocation firstLoc = locate();

        ConstantDeclarationParsingContext context{
            .context = Context::BLOCK,
            .accessModifier = AccessModifier::PRIVATE,
            .metadataItems = std::vector<MetadataItem>{},
        };
        auto result = parseConstantDeclaration(std::move(context));

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ValueDeclarationStatementNode>(std::move(result.declaration), firstLoc, lastLoc);
        return { .statement = std::move(node) };
    }

    BlockStatementParsingResult ModuleParser::parseBlockStatement() {
        std::vector<std::unique_ptr<StatementNode>> statements;
        std::vector<MetadataItem> metadataItems;

        SourceLocation firstLoc = locate();

        if (check(TokenKind::METADATA)) {
            auto result = parseMetadata();
            metadataItems = std::move(result.metadataItems);
        }

        if (!match(TokenKind::LEFT_BRACE)) {
            throw SyntaxError("Expected '{'", locate());
        }

        while (!check(TokenKind::RIGHT_BRACE)) {
            auto statementResult = parseStatement();
            statements.emplace_back(std::move(statementResult.statement));
        }

        if (!match(TokenKind::RIGHT_BRACE)) {
            throw SyntaxError("Expected '}'", locate());
        }

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<BlockStatementNode>(std::move(statements), firstLoc, lastLoc, std::move(metadataItems));
        return BlockStatementParsingResult{ .statement = std::move(node) };
    }

    ControlFlowStatementParsingResult ModuleParser::parseControlFlowStatement(StatementParsingContext context) {
        if (check(TokenKind::IF)) {
            auto result = parseIfStatement(context);
            return { .statement = std::move(result.statement) };
        }

        if (check(TokenKind::UNLESS)) {
            auto result = parseUnlessStatement(context);
            return { .statement = std::move(result.statement) };
        }

        if (check(TokenKind::SWITCH)) {
            auto result = parseSwitchStatement();
            return { .statement = std::move(result.statement) };
        }

        if (match(TokenKind::LABEL)) {
            if (!check(TokenKind::IDENTIFIER)) {
                throw SyntaxError("Expected identifier", locate());
            }
            auto label = constructCurrentIdentifierNode();

            if (check(TokenKind::WHILE)) {
                WhileStatementParsingContext whileContext{ .label = std::move(label), .allowWhileAsTerminator = context.allowWhileAsTerminator };
                auto result = parseWhileStatement(std::move(whileContext));

                return { .statement = std::move(result.statement) };
            }

            if (check(TokenKind::DO)) {
                DoWhileStatementParsingContext doWhileContext{ .label = std::move(label) };
                auto result = parseDoWhileStatement(std::move(doWhileContext));

                return { .statement = std::move(result.statement) };
            }

            if (check(TokenKind::FOR)) {
                ForStatementParsingContext forContext{ .label = std::move(label), .allowWhileAsTerminator = context.allowWhileAsTerminator };
                auto result = parseForStatement(std::move(forContext));

                return { .statement = std::move(result.statement) };
            }

            throw SyntaxError("Expected 'while', 'do' or 'for' after label declaration", locate());
        }

        if (check(TokenKind::WHILE)) {
            auto result = parseWhileStatement({ .label = nullptr, .allowWhileAsTerminator = context.allowWhileAsTerminator });
            return { .statement = std::move(result.statement) };
        }

        if (check(TokenKind::DO)) {
            auto result = parseDoWhileStatement({ nullptr });
            return { .statement = std::move(result.statement) };
        }

        if (check(TokenKind::FOR)) {
            auto result = parseForStatement({ .label = nullptr, .allowWhileAsTerminator = context.allowWhileAsTerminator });
            return { .statement = std::move(result.statement) };
        }

        if (check(TokenKind::RETURN)) {
            auto result = parseReturnStatement(context);
            return { .statement = std::move(result.statement) };
        }

        if (check(TokenKind::BREAK)) {
            auto result = parseBreakStatement(context);
            return { .statement = std::move(result.statement) };
        }

        if (check(TokenKind::CONTINUE)) {
            auto result = parseContinueStatement(context);
            return { .statement = std::move(result.statement) };
        }

        if (check(TokenKind::RELOAD)) {
            auto result = parseReloadStatement();
            return { .statement = std::move(result.statement) };
        }

        throw SyntaxError("Expected control flow statement", locate());
    }

    CommandStatementParsingResult ModuleParser::parseCommandStatement() {
        std::vector<std::vector<CommandPartItem>> commands;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::COMMAND)) {
            throw SyntaxError("Expected 'command' keyword", locate());
        }

        if (!match(TokenKind::LEFT_BRACE)) {
            throw SyntaxError("Expected '{'", locate());
        }

        while (check(TokenKind::VANILLA_COMMAND)) {
            std::vector<CommandPartItem> command;

            while (!match(TokenKind::COMMAND_END)) {
                const auto found = std::ranges::find(commandPartKindMap, peek().getKind(), &std::pair<TokenKind, CommandPartKind>::first);
                if (found == commandPartKindMap.end()) {
                    throw SyntaxError("Expected ')'", locate());
                }

                command.push_back({ .kind = found->second, .value = std::string(peek().getValue()), .location = locate() });
                advance();
            }

            commands.emplace_back(std::move(command));
        }

        if (!match(TokenKind::RIGHT_BRACE)) {
            throw SyntaxError("Expected '}'", locate());
        }

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<CommandStatementNode>(std::move(commands), firstLoc, lastLoc);
        return { .statement = std::move(node) };
    }

    IfStatementParsingResult ModuleParser::parseIfStatement(StatementParsingContext context) {
        std::unique_ptr<ExpressionNode> condition;                  // nullptr if the condition is a variable declaration
        std::unique_ptr<ValueDeclarationNode> conditionDeclaration; // nullptr if the condition is an expression
        std::unique_ptr<StatementNode> thenBranch;
        std::unique_ptr<StatementNode> elseBranch; // nullptr if no else branch

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::IF)) {
            throw SyntaxError("Expected 'if' keyword", locate());
        }

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        if (check(TokenKind::LET)) {
            VariableDeclarationParsingContext declarationContext{
                .context = Context::IF_STMT,
                .accessModifier = AccessModifier::PRIVATE,
                .metadataItems = std::vector<MetadataItem>{},
            };
            auto result = parseVariableDeclaration(std::move(declarationContext));
            conditionDeclaration = std::move(result.declaration);
        } else {
            auto result = parseExpression();
            condition = std::move(result.expression);
        }

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        auto result = parseStatement(context);
        thenBranch = std::move(result.statement);

        if (match(TokenKind::ELSE)) {
            auto result = parseStatement(context);
            elseBranch = std::move(result.statement);
        }

        SourceLocation lastLoc = locate();

        std::unique_ptr<IfStatementNode> node;
        if (conditionDeclaration) {
            node = std::make_unique<IfStatementNode>(std::move(conditionDeclaration), std::move(thenBranch), std::move(elseBranch), firstLoc, lastLoc);
        } else {
            node = std::make_unique<IfStatementNode>(std::move(condition), std::move(thenBranch), std::move(elseBranch), firstLoc, lastLoc);
        }

        return { .statement = std::move(node) };
    }

    UnlessStatementParsingResult ModuleParser::parseUnlessStatement(StatementParsingContext context) {
        std::unique_ptr<ExpressionNode> condition;                  // nullptr if the condition is a variable declaration
        std::unique_ptr<ValueDeclarationNode> conditionDeclaration; // nullptr if the condition is an expression

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::UNLESS)) {
            throw SyntaxError("Expected 'unless' keyword", locate());
        }

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        if (check(TokenKind::LET)) {
            VariableDeclarationParsingContext declarationContext{
                .context = Context::UNLESS_STMT,
                .accessModifier = AccessModifier::PRIVATE,
                .metadataItems = std::vector<MetadataItem>{},
            };
            auto result = parseVariableDeclaration(std::move(declarationContext));
            conditionDeclaration = std::move(result.declaration);
        } else {
            auto result = parseExpression();
            condition = std::move(result.expression);
        }

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        auto branchResult = parseStatement(context);

        SourceLocation lastLoc = locate();

        std::unique_ptr<UnlessStatementNode> node;
        if (conditionDeclaration) {
            node = std::make_unique<UnlessStatementNode>(std::move(conditionDeclaration), std::move(branchResult.statement), firstLoc, lastLoc);
        } else {
            node = std::make_unique<UnlessStatementNode>(std::move(condition), std::move(branchResult.statement), firstLoc, lastLoc);
        }

        return { .statement = std::move(node) };
    }

    SwitchStatementParsingResult ModuleParser::parseSwitchStatement() {
        SourceLocation firstLoc = locate();

        if (!match(TokenKind::SWITCH)) {
            throw SyntaxError("Expected 'switch' keyword", locate());
        }

        if (peek(1).getKind() == TokenKind::LET) {
            auto result = parseTypeMatch();

            SourceLocation lastLoc = locate();

            auto node = std::make_unique<SwitchStatementNode>(std::move(result.conditionDeclaration), std::move(result.items), std::move(result.defaultCaseBody), firstLoc, lastLoc);
            return { .statement = std::move(node) };
        }

        auto result = parseExpressionMatch();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<SwitchStatementNode>(std::move(result.conditionExpression), std::move(result.items), std::move(result.defaultCaseBody), firstLoc, lastLoc);
        return { .statement = std::move(node) };
    }

    WhileStatementParsingResult ModuleParser::parseWhileStatement(WhileStatementParsingContext context) {
        auto label = std::move(context.label);
        std::unique_ptr<ExpressionNode> condition;                  // nullptr if the condition is a variable declaration
        std::unique_ptr<ValueDeclarationNode> conditionDeclaration; // nullptr if the condition is an expression
        std::unique_ptr<StatementNode> body;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::WHILE)) {
            throw SyntaxError("Expected 'while'", locate());
        }

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        if (check(TokenKind::LET)) {
            VariableDeclarationParsingContext declarationContext{
                .context = Context::WHILE_STMT,
                .accessModifier = AccessModifier::PRIVATE,
                .metadataItems = std::vector<MetadataItem>{},
            };
            auto result = parseVariableDeclaration(std::move(declarationContext));
            conditionDeclaration = std::move(result.declaration);
        } else {
            auto result = parseExpression();
            condition = std::move(result.expression);
        }

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')' after while condition", locate());
        }

        auto result = parseStatement({ .allowWhileAsTerminator = context.allowWhileAsTerminator });
        body = std::move(result.statement);

        SourceLocation lastLoc = locate();

        std::unique_ptr<WhileStatementNode> node;
        if (conditionDeclaration) {
            node = std::make_unique<WhileStatementNode>(std::move(label), std::move(conditionDeclaration), std::move(body), firstLoc, lastLoc);
        } else {
            node = std::make_unique<WhileStatementNode>(std::move(label), std::move(condition), std::move(body), firstLoc, lastLoc);
        }

        return { .statement = std::move(node) };
    }

    DoWhileStatementParsingResult ModuleParser::parseDoWhileStatement(DoWhileStatementParsingContext context) {
        SourceLocation firstLoc = locate();

        if (!match(TokenKind::DO)) {
            throw SyntaxError("Expected 'do'", locate());
        }

        auto bodyResult = parseStatement({ .allowWhileAsTerminator = true });

        if (!match(TokenKind::WHILE)) {
            throw SyntaxError("Expected 'while'", locate());
        }

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        auto conditionResult = parseExpression();

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<DoWhileStatementNode>(std::move(context.label), std::move(bodyResult.statement), std::move(conditionResult.expression), firstLoc, lastLoc);
        return { .statement = std::move(node) };
    }

    ForStatementParsingResult ModuleParser::parseForStatement(ForStatementParsingContext context) {
        auto label = std::move(context.label);
        std::unique_ptr<ValueDeclarationNode> loopVariable;
        std::unique_ptr<ExpressionNode> iterableExpression;
        std::unique_ptr<StatementNode> body;

        SourceLocation firstLoc = locate();

        if (!match(TokenKind::FOR)) {
            throw SyntaxError("Expected 'for'", locate());
        }

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        SourceLocation letPrimaryBegin = locate();
        auto letPrimaryResult = parseLetPrimary();
        SourceLocation letPrimaryEnd = locate();
        loopVariable = std::make_unique<ValueDeclarationNode>(
            ValueKind::VARIABLE,
            Context::FOR_STMT,
            AccessModifier::PRIVATE,
            std::move(letPrimaryResult.name),
            std::move(letPrimaryResult.type),
            nullptr,
            false,
            letPrimaryBegin,
            letPrimaryEnd,
            std::vector<MetadataItem>{}
        );

        if (!match(TokenKind::IN_KEYWORD)) {
            throw SyntaxError("Expected 'in'", locate());
        }

        auto iterableExpressionResult = parseExpression();
        iterableExpression = std::move(iterableExpressionResult.expression);

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        auto bodyResult = parseStatement({ .allowWhileAsTerminator = context.allowWhileAsTerminator });
        body = std::move(bodyResult.statement);

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ForStatementNode>(std::move(label), std::move(loopVariable), std::move(iterableExpression), std::move(body), firstLoc, lastLoc);
        return { .statement = std::move(node) };
    }

    ReturnStatementParsingResult ModuleParser::parseReturnStatement(StatementParsingContext context) {
        SourceLocation firstLoc = locate();

        if (!match(TokenKind::RETURN)) {
            throw SyntaxError("Expected 'return' keyword", locate());
        }

        if (stmtEnd(context)) {
            SourceLocation lastLoc = locate();

            auto node = std::make_unique<ReturnStatementNode>(nullptr, firstLoc, lastLoc);
            return { .statement = std::move(node) };
        }

        auto result = parseExpression();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ReturnStatementNode>(std::move(result.expression), firstLoc, lastLoc);
        return { .statement = std::move(node) };
    }

    BreakStatementParsingResult ModuleParser::parseBreakStatement(StatementParsingContext context) {
        SourceLocation firstLoc = locate();

        if (!match(TokenKind::BREAK)) {
            throw SyntaxError("Expected 'break' keyword", locate());
        }

        if (stmtEnd(context)) {
            SourceLocation lastLoc = locate();

            auto node = std::make_unique<BreakStatementNode>(nullptr, firstLoc, lastLoc);
            return { .statement = std::move(node) };
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        auto label = constructCurrentIdentifierNode();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<BreakStatementNode>(std::move(label), firstLoc, lastLoc);
        return { .statement = std::move(node) };
    }

    ContinueStatementParsingResult ModuleParser::parseContinueStatement(StatementParsingContext context) {
        SourceLocation firstLoc = locate();

        if (!match(TokenKind::CONTINUE)) {
            throw SyntaxError("Expected 'continue' keyword", locate());
        }

        if (stmtEnd(context)) {
            SourceLocation lastLoc = locate();

            auto node = std::make_unique<ContinueStatementNode>(nullptr, firstLoc, lastLoc);
            return { .statement = std::move(node) };
        }

        if (!check(TokenKind::IDENTIFIER)) {
            throw SyntaxError("Expected identifier", locate());
        }
        auto label = constructCurrentIdentifierNode();

        SourceLocation lastLoc = locate();

        auto node = std::make_unique<ContinueStatementNode>(std::move(label), firstLoc, lastLoc);
        return { .statement = std::move(node) };
    }

    ReloadStatementParsingResult ModuleParser::parseReloadStatement() {
        SourceLocation firstLoc = locate();

        if (!match(TokenKind::RELOAD)) {
            throw SyntaxError("Expected 'reload' to start reload statement", locate());
        }

        SourceLocation lastLoc = locate();

        return { .statement = std::make_unique<ReloadStatementNode>(firstLoc, lastLoc) };
    }

    ExpressionMatchParsingResult ModuleParser::parseExpressionMatch() {
        std::vector<ExpressionMatchItem> items;
        std::unique_ptr<StatementNode> defaultCaseBody;

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        auto conditionResult = parseExpression();

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        if (!match(TokenKind::LEFT_BRACE)) {
            throw SyntaxError("Expected '{'", locate());
        }

        do {
            auto result = parseExpressionCase();
            items.emplace_back(std::move(result.item));
        } while (check(TokenKind::CASE));

        if (check(TokenKind::DEFAULT)) {
            auto result = parseDefaultCase();
            defaultCaseBody = std::move(result.body);
        }

        if (!match(TokenKind::RIGHT_BRACE)) {
            throw SyntaxError("Expected '}'", locate());
        }

        return {
            .conditionExpression = std::move(conditionResult.expression),
            .items = std::move(items),
            .defaultCaseBody = std::move(defaultCaseBody),
        };
    }

    TypeMatchParsingResult ModuleParser::parseTypeMatch() {
        std::vector<TypeMatchItem> items;
        std::unique_ptr<StatementNode> defaultCaseBody;

        if (!match(TokenKind::LEFT_PARENTHESIS)) {
            throw SyntaxError("Expected '('", locate());
        }

        VariableDeclarationParsingContext context{
            .context = Context::SWITCH_STMT,
            .accessModifier = AccessModifier::PRIVATE,
            .metadataItems = std::vector<MetadataItem>{},
        };
        auto conditionResult = parseVariableDeclaration(std::move(context));

        if (!match(TokenKind::RIGHT_PARENTHESIS)) {
            throw SyntaxError("Expected ')'", locate());
        }

        if (!match(TokenKind::LEFT_BRACE)) {
            throw SyntaxError("Expected '{'", locate());
        }

        do {
            auto result = parseTypeCase();
            items.emplace_back(std::move(result.item));
        } while (check(TokenKind::CASE));

        if (check(TokenKind::DEFAULT)) {
            auto result = parseDefaultCase();
            defaultCaseBody = std::move(result.body);
        }

        if (!match(TokenKind::RIGHT_BRACE)) {
            throw SyntaxError("Expected '}'", locate());
        }

        return {
            .conditionDeclaration = std::move(conditionResult.declaration),
            .items = std::move(items),
            .defaultCaseBody = std::move(defaultCaseBody),
        };
    }

    ExpressionCaseParsingResult ModuleParser::parseExpressionCase() {
        if (!match(TokenKind::CASE)) {
            throw SyntaxError("Expected 'case' keyword", locate());
        }

        auto expressionResult = parseExpression();

        if (!match(TokenKind::ARROW)) {
            throw SyntaxError("Expected '->'", locate());
        }

        auto bodyResult = parseStatement();

        ExpressionMatchItem item{
            .expression = std::move(expressionResult.expression),
            .body = std::move(bodyResult.statement),
        };

        return { .item = std::move(item) };
    }

    TypeCaseParsingResult ModuleParser::parseTypeCase() {
        std::unique_ptr<ExpressionNode> guardExpression;

        if (!match(TokenKind::CASE)) {
            throw SyntaxError("Expected 'case' keyword", locate());
        }

        auto typeResult = parseType();

        if (match(TokenKind::WHEN)) {
            auto result = parseExpression();
            guardExpression = std::move(result.expression);
        }

        if (!match(TokenKind::ARROW)) {
            throw SyntaxError("Expected '->'", locate());
        }

        auto bodyResult = parseStatement();

        TypeMatchItem item{
            .type = std::move(typeResult.type),
            .body = std::move(bodyResult.statement),
            .guardExpression = std::move(guardExpression),
        };

        return { .item = std::move(item) };
    }

    DefaultCaseParsingResult ModuleParser::parseDefaultCase() {
        if (!match(TokenKind::DEFAULT)) {
            throw SyntaxError("Expected 'default' keyword", locate());
        }

        if (!match(TokenKind::ARROW)) {
            throw SyntaxError("Expected '->'", locate());
        }

        auto result = parseStatement();

        return { .body = std::move(result.statement) };
    }
} // namespace vnlc
