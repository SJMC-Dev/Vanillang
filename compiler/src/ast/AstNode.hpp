#pragma once

#include "common/SourceLocation.hpp"
#include <concepts>
#include <cstdint>

namespace vnlc {
    class AstNode;
    template <typename T>
    concept astNode = std::derived_from<T, AstNode>;

    class AstNode {
    protected:
        enum class Tag : std::uint8_t { // should be in the pre order of the AST hierarchy
            AST,
            DECLARATION,
            VALUE_DECLARATION,
            FUNCTION_DECLARATION,
            TYPE_DECLARATION,
            STRUCT_DECLARATION,
            CLASS_DECLARATION,
            INTERFACE_DECLARATION,
            ENUM_MEMBER_DECLARATION,
            ENUM_DECLARATION,
            OPAQUE_DECLARATION,
            TYPE_ALIAS_DECLARATION,
            IMPORT_DECLARATION,
            EXPRESSION,
            PRIMARY_EXPRESSION,
            IDENTIFIER_EXPRESSION,
            GENERIC_EXPRESSION,
            KEYWORD_EXPRESSION,
            LITERAL_EXPRESSION,
            NUMBER_LITERAL_EXPRESSION,
            BOOLEAN_LITERAL_EXPRESSION,
            STRING_LITERAL_EXPRESSION,
            LIST_LITERAL_EXPRESSION,
            DICT_LITERAL_EXPRESSION,
            SELECTOR_LITERAL_EXPRESSION,
            UNARY_EXPRESSION,
            BINARY_EXPRESSION,
            RANGE_EXPRESSION,
            INSTANCEOF_EXPRESSION,
            CONDITIONAL_EXPRESSION,
            FUNCTION_CALL_EXPRESSION,
            SUBSCRIPT_EXPRESSION,
            MEMBER_ACCESS_EXPRESSION,
            IDENTIFIER,
            MODULE,
            STATEMENT,
            BLOCK_STATEMENT,
            ASSIGNMENT_STATEMENT,
            EXPRESSION_STATEMENT,
            VALUE_DECLARATION_STATEMENT,
            COMMAND_STATEMENT,
            CONTROL_FLOW_STATEMENT,
            IF_STATEMENT,
            UNLESS_STATEMENT,
            LOOP_STATEMENT,
            FOR_STATEMENT,
            WHILE_STATEMENT,
            DO_WHILE_STATEMENT,
            SWITCH_STATEMENT,
            RETURN_STATEMENT,
            BREAK_STATEMENT,
            CONTINUE_STATEMENT,
            RELOAD_STATEMENT,
            TYPE_ANNOTATION,
            OPTIONAL_TYPE_ANNOTATION,
            PRIMITIVE_TYPE_ANNOTATION,
            FUNCTION_TYPE_ANNOTATION,
            CUSTOMIZED_TYPE_ANNOTATION,
        } tag;

        SourceLocation location;

        // lastTokenLoc is the location of the following token after the end of this node
        AstNode(Tag tag, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc);

    public:
        static constexpr Tag minTag = Tag::AST;
        static constexpr Tag maxTag = Tag::CUSTOMIZED_TYPE_ANNOTATION;

        template <astNode To, astNode From>
        [[nodiscard]] static To* cast(From* node) noexcept;

        AstNode() = delete;

        [[nodiscard]] const SourceLocation& locate() const noexcept;

        void resetLocation(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;
        void resetLocation(const SourceLocation& location) noexcept;

        virtual ~AstNode() = default;
    };
} // namespace vnlc

#include "ast/AstNode.ipp"
