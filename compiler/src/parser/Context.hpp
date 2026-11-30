#pragma once

#include "ast/AstItem.hpp"
#include "ast/IdentifierNode.hpp"
#include "config/Config.hpp"
#include "enum/Enum.hpp"
#include <memory>
#include <string>
#include <vector>

namespace vnlc {
    struct ModuleParsingContext {
        const Config& config;
    };

    struct VariableDeclarationParsingContext {
        Context context;
        AccessModifier accessModifier;
        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct ConstantDeclarationParsingContext {
        Context context;
        AccessModifier accessModifier;
        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct FunctionDeclarationParsingContext {
        FunctionImplementation implementation;
        Context context;
        AccessModifier accessModifier;
        FunctionReceiverKind binding;

        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct TypeDeclarationParsingContext {
        AccessModifier accessModifier;
        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct ClassDeclarationParsingContext {
        AccessModifier accessModifier;
        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct InterfaceDeclarationParsingContext {
        AccessModifier accessModifier;
        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct EnumDeclarationParsingContext {
        AccessModifier accessModifier;
        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct OpaqueDeclarationParsingContext {
        AccessModifier accessModifier;
        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct TypeAliasDeclarationParsingContext {
        AccessModifier accessModifier;
        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct ConstructorParsingContext {
        AccessModifier accessModifier;

        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct ForStatementParsingContext {
        std::unique_ptr<IdentifierNode> label; // nullptr if no label
    };

    struct IdentifierLikeParsingContext {
        std::vector<std::string> prefix;
    };

    struct LetPrimaryParsingContext {
        ValueKind kind;
    };

    struct OperatorDeclarationParsingContext {
        FunctionImplementation implementation;
        Context context;
        AccessModifier accessModifier;

        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct PropertyParsingContext {
        ValueKind kind;
        AccessModifier accessModifier;

        bool hasMetadata;
        std::vector<MetadataItem> metadataItems;
    };

    struct WhileStatementParsingContext {
        std::unique_ptr<IdentifierNode> label; // nullptr if no label
    };
} // namespace vnlc
