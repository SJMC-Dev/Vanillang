#pragma once

#include <cstdint>

namespace vnlc {
    enum class AccessModifier : std::uint8_t {
        PUBLIC,
        PACKAGE,
        PROTECTED,
        PRIVATE,
    };

    enum class Context : std::uint8_t {
        MODULE,
        FUNCTION,
        STRUCT,
        CLASS,
        INTERFACE,
        ENUM,
        ENUM_MEMBER,
        OPAQUE,
        BLOCK,
        IF_STMT,
        UNLESS_STMT,
        SWITCH_STMT,
        WHILE_STMT,
        FOR_STMT,
    };

    enum class ValueKind : std::uint8_t {
        VARIABLE,
        CONSTANT,
        PARAMETER,
        INSTANCE_PROPERTY,
        WEAK_PROPERTY,
        STATIC_PROPERTY,
        STATIC_CONST_PROPERTY,
        ENUM_ASSOCIATED_VALUE,
    };

    enum class FunctionKind : std::uint8_t {
        FUNCTION,
        OPERATOR,
        CONSTRUCTOR,
    };

    enum class FunctionReceiverKind : std::uint8_t {
        STATIC,
        INSTANCE,
    };

    enum class FunctionBindingTime : std::uint8_t {
        COMPILE_TIME,
        RUNTIME,
    };

    enum class OperatorName : std::uint8_t {
        ADDITION,
        SUBTRACTION,
        MULTIPLICATION,
        DIVISION,
        INTEGER_DIVISION,
        MODULO,
        EXPONENT,
        EQUAL,
        COMPARISON,
        BITWISE_AND,
        BITWISE_OR,
        BITWISE_XOR,
        BITWISE_NOT,
        SHIFT_LEFT,
        SHIFT_RIGHT,
        SHIFT_RIGHT_UNSIGNED,
        CALL,
        SUBSCRIPT,
        RANGE,
    };

    enum class ExpressionKeyword : std::uint8_t {
        INT,
        LONG,
        FLOAT,
        DOUBLE,
        BOOLEAN,
        STRING,
        LIST,
        DICT,
        VOID,
        THIS,
        SUPER,
        NONE,
        CALLEE,
        VERSION,
    };

    enum class UnaryExpressionKind : std::uint8_t {
        UNARY_PLUS,
        UNARY_MINUS,
        LOGICAL_NOT,
        BITWISE_NOT,
    };

    enum class BinaryExpressionKind : std::uint8_t {
        ADDITION,
        SUBTRACTION,
        MULTIPLICATION,
        DIVISION,
        INTEGER_DIVISION,
        MODULO,
        EXPONENT,
        EQUAL,
        REFERENCE_EQUAL,
        NOT_EQUAL,
        REFERENCE_NOT_EQUAL,
        GREATER_THAN,
        GREATER_THAN_OR_EQUAL,
        LESS_THAN,
        LESS_THAN_OR_EQUAL,
        COMPARISON,
        LOGICAL_AND,
        LOGICAL_OR,
        BITWISE_AND,
        BITWISE_OR,
        BITWISE_XOR,
        SHIFT_LEFT,
        SHIFT_RIGHT,
        SHIFT_RIGHT_UNSIGNED,
        NULLISH_COALESCING,
    };

    enum class MemberAccessKind : std::uint8_t {
        MEMBER_ACCESS,
        OPTIONAL_MEMBER_ACCESS,
    };

    enum class PrimitiveTypeKind : std::uint8_t {
        INT,
        LONG,
        FLOAT,
        DOUBLE,
        BOOLEAN,
        STRING,
        LIST,
        DICT,
        VOID,
    };

    enum class FunctionTypeKind : std::uint8_t {
        FUNC,
        META,
        SHAD,
    };

    enum class CustomizedTypeKind : std::uint8_t {
        STRUCT,
        CLASS,
        INTERFACE,
        ENUM,
        ENUM_MEMBER,
        OPAQUE,
    };

    enum class SelectorKind : std::uint8_t {
        NEAREST_PLAYER,   // @p
        RANDOM_PLAYER,    // @r
        ALL_PLAYERS,      // @a
        ALL_ENTITIES,     // @e
        CURRENT_EXECUTOR, // @s
        NEAREST_ENTITY,   // @n
    };

    enum class AssignmentKind : std::uint8_t {
        ASSIGNMENT,                      // =
        NULLISH_COALESCING_ASSIGNMENT,   // ??=
        ADDITION_ASSIGNMENT,             // +=
        SUBTRACTION_ASSIGNMENT,          // -=
        MULTIPLICATION_ASSIGNMENT,       // *=
        DIVISION_ASSIGNMENT,             // /=
        INTEGER_DIVISION_ASSIGNMENT,     // //=
        MODULO_ASSIGNMENT,               // %=
        EXPONENT_ASSIGNMENT,             // **=
        BITWISE_AND_ASSIGNMENT,          // &=
        BITWISE_OR_ASSIGNMENT,           // |=
        BITWISE_XOR_ASSIGNMENT,          // ^=
        SHIFT_LEFT_ASSIGNMENT,           // <<=
        SHIFT_RIGHT_ASSIGNMENT,          // >>=
        SHIFT_RIGHT_UNSIGNED_ASSIGNMENT, // >>>=
    };

    enum class CommandPartKind : std::uint8_t {
        TEXT,
        MACRO_ARGUMENT, // $(...)
        PLACEHOLDER,    // %(...)
    };
} // namespace vnlc