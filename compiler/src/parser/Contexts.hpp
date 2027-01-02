#pragma once

#include "ast/AstItem.hpp"
#include "ast/IdentifierNode.hpp"
#include "common/Enums.hpp"
#include <memory>
#include <vector>

namespace vnlc {
    struct VariableDeclarationParsingContext {
        Context context;
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct ConstantDeclarationParsingContext {
        Context context;
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct FunctionDeclarationParsingContext {
        FunctionKind kind;
        Context context;
        AccessModifier accessModifier;
        FunctionReceiverKind receiverKind;
        bool includeOverrideKeyword;

        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct TypeDeclarationParsingContext {
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct StructDeclarationParsingContext {
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct ClassDeclarationParsingContext {
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct InterfaceDeclarationParsingContext {
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct EnumDeclarationParsingContext {
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct OpaqueDeclarationParsingContext {
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct TypeAliasDeclarationParsingContext {
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct ConstructorParsingContext {
        Context context;
        AccessModifier accessModifier;

        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct ForStatementParsingContext {
        std::unique_ptr<IdentifierNode> label; // nullptr if no label
        bool allowWhileAsTerminator;
    };

    struct OperatorParsingContext {
        Context context;
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct EnumMemberParsingContext {
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct NonEnumMemberItemParsingContext {
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct EnumPropertyParsingContext {
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct StructPropertyParsingContext {
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct ClassPropertyParsingContext {
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct MethodParsingContext {
        Context context;
        AccessModifier accessModifier;
        std::vector<MetadataItem> metadataItems; // empty if no metadata
    };

    struct WhileStatementParsingContext {
        std::unique_ptr<IdentifierNode> label; // nullptr if no label
        bool allowWhileAsTerminator;
    };

    struct DoWhileStatementParsingContext {
        std::unique_ptr<IdentifierNode> label; // nullptr if no label
    };

    struct StatementParsingContext {
        bool allowWhileAsTerminator = false;
    };

    struct ExpressionParsingContext {
        bool allowCommaAsSeparator = false;
    };
} // namespace vnlc
