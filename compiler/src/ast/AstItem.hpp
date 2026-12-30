#pragma once

#include "ast/IdentifierNode.hpp"
#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include <memory>
#include <string>
#include <vector>

namespace vnlc {
    class ExpressionNode;
    class LiteralExpressionNode;
    class StatementNode;
    class TypeAnnotationNode;

    struct ImportPathItem {
        std::vector<std::unique_ptr<IdentifierNode>> namePrefix;
        std::vector<ImportPathItem> nameSuffixes; // empty if no suffix in braces
        std::unique_ptr<IdentifierNode> alias;    // nullptr if no alias

        bool self = false;
        bool wildcard = false;
    };

    struct MetadataItem {
        std::unique_ptr<IdentifierNode> key;
        std::vector<std::unique_ptr<LiteralExpressionNode>> values; // empty if no value
    };

    struct DictEntryItem {
        std::string key;
        std::unique_ptr<ExpressionNode> value;
    };

    struct SelectorArgumentItem {
        std::string key;
        std::unique_ptr<ExpressionNode> value;
        bool negated;
    };

    struct ExpressionMatchItem {
        std::unique_ptr<ExpressionNode> expression;
        std::unique_ptr<StatementNode> body;
    };

    struct TypeMatchItem {
        std::unique_ptr<TypeAnnotationNode> type;
        std::unique_ptr<StatementNode> body;
        std::unique_ptr<ExpressionNode> guardExpression; // nullptr if no guard expression
    };

    struct GenericParameterItem {
        std::unique_ptr<IdentifierNode> name;
    };

    struct CustomizedTypePartItem {
        std::unique_ptr<IdentifierNode> name;
        std::vector<std::unique_ptr<TypeAnnotationNode>> genericArguments; // empty if no generic argument
    };

    struct CommandPartItem {
        CommandPartKind kind;
        std::string value;
        SourceLocation location;
    };
} // namespace vnlc
