#pragma once

#include "ast/IdentifierNode.hpp"
#include "ast/TypeAnnotationNode.hpp"
#include "enum/Enum.hpp"
#include <memory>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace vnlc {
    class ExpressionNode;
    class StatementNode;

    struct GenericConstraintItem {
        struct NullableConstraint {};

        struct InheritanceConstraint {
            std::unique_ptr<TypeAnnotationNode> baseClass;
        };

        struct ImplementationConstraint {
            std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces;
        };

        struct OperatorConstraint {
            OperatorName op;
            std::vector<std::unique_ptr<TypeAnnotationNode>> parameters; // empty if no parameter
            std::unique_ptr<TypeAnnotationNode> returnType;
        };

        std::unique_ptr<IdentifierNode> name;
        std::variant<NullableConstraint, InheritanceConstraint, ImplementationConstraint, OperatorConstraint> constraint;
    };

    struct ImportPathItem {
        std::vector<std::unique_ptr<IdentifierNode>> namePrefix;
        std::vector<ImportPathItem> nameSuffixes; // empty if no suffix in braces
        std::unique_ptr<IdentifierNode> alias;    // nullptr if no alias

        bool self = false;
        bool wildcard = false;
    };

    struct MetadataItem {
        std::unique_ptr<IdentifierNode> key;
        std::optional<std::string> value;
    };

    struct SelectorArgumentItem {
        std::string key;
        bool negated;
        std::unique_ptr<ExpressionNode> value;
    };

    struct LiteralMatchItem {
        std::unique_ptr<ExpressionNode> literal;
        std::unique_ptr<StatementNode> body;
    };

    struct TypeMatchItem {
        std::unique_ptr<TypeAnnotationNode> type;
        std::unique_ptr<StatementNode> body;
        std::unique_ptr<ExpressionNode> guardExpression; // nullptr if no guard expression
    };
} // namespace vnlc
