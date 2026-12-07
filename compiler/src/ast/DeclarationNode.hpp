#pragma once

#include "ast/AstItem.hpp"
#include "ast/AstNode.hpp"
#include "ast/ExpressionNode.hpp"
#include "ast/IdentifierNode.hpp"
#include "ast/StatementNode.hpp"
#include "ast/TypeAnnotationNode.hpp"
#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include <memory>
#include <vector>

namespace vnlc {
    class BlockStatementNode;

    class DeclarationNode : public AstNode {
    private:
        AccessModifier accessModifier;
        std::unique_ptr<IdentifierNode> name; // empty identifier string if not specified

        bool includeMetadata;
        std::vector<MetadataItem> metadataItems;

    protected:
        DeclarationNode(AccessModifier accessModifier, std::unique_ptr<IdentifierNode>&& name, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;
        DeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

    public:
        DeclarationNode() = delete;

        [[nodiscard]] AccessModifier getAccessModifier() const noexcept;
        [[nodiscard]] const IdentifierNode& getName() const noexcept;
        [[nodiscard]] bool doesIncludeMetadata() const noexcept;
        [[nodiscard]] const std::vector<MetadataItem>& getMetadataItems() const noexcept;
    };

    class ValueDeclarationNode : public DeclarationNode {
    private:
        ValueKind kind;
        Context context;

        std::unique_ptr<TypeAnnotationNode> type;    // nullptr if no type annotation
        std::unique_ptr<ExpressionNode> initializer; // nullptr if no initializer

        bool includeTryKeyword;

    public:
        ValueDeclarationNode() = delete;

        ValueDeclarationNode(
            ValueKind kind,
            Context context,
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::unique_ptr<TypeAnnotationNode>&& type,
            std::unique_ptr<ExpressionNode>&& initializer,
            bool includeTryKeyword,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        ValueDeclarationNode(
            ValueKind kind,
            Context context,
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::unique_ptr<TypeAnnotationNode>&& type,
            std::unique_ptr<ExpressionNode>&& initializer,
            bool includeTryKeyword,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] ValueKind getKind() const noexcept;
        [[nodiscard]] Context getContext() const noexcept;
        [[nodiscard]] const TypeAnnotationNode* getType() const noexcept;
        [[nodiscard]] const ExpressionNode* getInitializer() const noexcept;
        [[nodiscard]] bool doesIncludeTryKeyword() const noexcept;
    };

    class FunctionDeclarationNode : public DeclarationNode {
    private:
        FunctionKind kind;
        Context context;
        FunctionReceiverKind receiverKind;
        FunctionBindingTime bindingTime;

        std::vector<std::unique_ptr<ValueDeclarationNode>> parameters;
        std::unique_ptr<TypeAnnotationNode> returnType; // nullptr if the return type is omitted or declared as a constructor
        std::unique_ptr<BlockStatementNode> body;       // nullptr if declared in an interface

        std::vector<GenericParameterItem> genericParameters; // empty if no generic parameters

    public:
        FunctionDeclarationNode() = delete;

        FunctionDeclarationNode(
            FunctionKind kind,
            Context context,
            AccessModifier accessModifier,
            FunctionReceiverKind receiverKind,
            FunctionBindingTime bindingTime,
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& parameters,
            std::unique_ptr<TypeAnnotationNode>&& returnType,
            std::unique_ptr<BlockStatementNode>&& body,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        FunctionDeclarationNode(
            FunctionKind kind,
            Context context,
            AccessModifier accessModifier,
            FunctionReceiverKind receiverKind,
            FunctionBindingTime bindingTime,
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& parameters,
            std::unique_ptr<TypeAnnotationNode>&& returnType,
            std::unique_ptr<BlockStatementNode>&& body,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] FunctionKind getKind() const noexcept;
        [[nodiscard]] Context getContext() const noexcept;
        [[nodiscard]] FunctionReceiverKind getReceiverKind() const noexcept;
        [[nodiscard]] FunctionBindingTime getBindingTime() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<ValueDeclarationNode>>& getParameters() const noexcept;
        [[nodiscard]] const TypeAnnotationNode* getReturnType() const noexcept;
        [[nodiscard]] const BlockStatementNode* getBody() const noexcept;
        [[nodiscard]] const std::vector<GenericParameterItem>& getGenericParameters() const noexcept;
    };

    class TypeDeclarationNode : public DeclarationNode {
    private:
        std::vector<GenericParameterItem> genericParameters; // empty if no generic parameters

    protected:
        TypeDeclarationNode(
            std::vector<GenericParameterItem>&& genericParameters,
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;
        TypeDeclarationNode(
            std::vector<GenericParameterItem>&& genericParameters,
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

    public:
        TypeDeclarationNode() = delete;

        [[nodiscard]] const std::vector<GenericParameterItem>& getGenericParameters() const noexcept;
    };

    class StructDeclarationNode : public TypeDeclarationNode {
    private:
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces; // empty if no implemented interfaces

        std::vector<std::unique_ptr<ValueDeclarationNode>> properties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> methods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> constructors;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

    public:
        StructDeclarationNode() = delete;

        StructDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& properties,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& methods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& constructors,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        StructDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& properties,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& methods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& constructors,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getImplementedInterfaces() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<ValueDeclarationNode>>& getProperties() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getMethods() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getConstructors() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getOperators() const noexcept;
    };

    class ClassDeclarationNode : public TypeDeclarationNode {
    private:
        bool final;

        std::unique_ptr<TypeAnnotationNode> baseClass;                          // nullptr if no base class
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces; // empty if no implemented interfaces

        std::vector<std::unique_ptr<ValueDeclarationNode>> properties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> methods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> constructors;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

    public:
        ClassDeclarationNode() = delete;

        ClassDeclarationNode(
            AccessModifier accessModifier,
            bool final,
            std::unique_ptr<IdentifierNode>&& name,
            std::unique_ptr<TypeAnnotationNode>&& baseClass,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& properties,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& methods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& constructors,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        ClassDeclarationNode(
            AccessModifier accessModifier,
            bool final,
            std::unique_ptr<IdentifierNode>&& name,
            std::unique_ptr<TypeAnnotationNode>&& baseClass,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& properties,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& methods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& constructors,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] bool isFinal() const noexcept;
        [[nodiscard]] const TypeAnnotationNode* getBaseClass() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getImplementedInterfaces() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<ValueDeclarationNode>>& getProperties() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getMethods() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getConstructors() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getOperators() const noexcept;
    };

    class InterfaceDeclarationNode : public TypeDeclarationNode {
    private:
        std::vector<std::unique_ptr<FunctionDeclarationNode>> methods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

    public:
        InterfaceDeclarationNode() = delete;

        InterfaceDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& methods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        InterfaceDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& methods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getMethods() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getOperators() const noexcept;
    };

    class EnumMemberNode : public TypeDeclarationNode {
    private:
        std::vector<std::unique_ptr<ValueDeclarationNode>> associatedValues;

    public:
        EnumMemberNode() = delete;

        EnumMemberNode(
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& associatedValues,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        EnumMemberNode(
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& associatedValues,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] const std::vector<std::unique_ptr<ValueDeclarationNode>>& getAssociatedValues() const noexcept;
    };

    class EnumDeclarationNode : public TypeDeclarationNode {
    private:
        std::vector<std::unique_ptr<EnumMemberNode>> members;
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces;
        std::vector<std::unique_ptr<ValueDeclarationNode>> staticProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> methods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

    public:
        EnumDeclarationNode() = delete;

        EnumDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<EnumMemberNode>>&& members,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& staticProperties,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& methods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        EnumDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<EnumMemberNode>>&& members,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& staticProperties,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& methods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] const std::vector<std::unique_ptr<EnumMemberNode>>& getMembers() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getImplementedInterfaces() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<ValueDeclarationNode>>& getStaticProperties() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getMethods() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getOperators() const noexcept;
    };

    class OpaqueDeclarationNode : public TypeDeclarationNode {
    private:
        std::unique_ptr<TypeAnnotationNode> baseOpaqueType;                     // nullptr if no base type
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces; // empty if no implemented interfaces

        std::vector<std::unique_ptr<FunctionDeclarationNode>> methods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

    public:
        OpaqueDeclarationNode() = delete;

        OpaqueDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::unique_ptr<TypeAnnotationNode>&& baseOpaqueType,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& methods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        OpaqueDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::unique_ptr<TypeAnnotationNode>&& baseOpaqueType,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& methods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] const TypeAnnotationNode* getBaseOpaqueType() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getImplementedInterfaces() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getMethods() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getOperators() const noexcept;
    };

    class TypeAliasDeclarationNode : public TypeDeclarationNode {
    private:
        std::unique_ptr<TypeAnnotationNode> originalType;

    public:
        TypeAliasDeclarationNode() = delete;

        TypeAliasDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::unique_ptr<TypeAnnotationNode>&& originalType,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        TypeAliasDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::unique_ptr<TypeAnnotationNode>&& originalType,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] const TypeAnnotationNode& getOriginalType() const noexcept;
    };

    class ImportDeclarationNode : public DeclarationNode {
    private:
        ImportPathItem paths;

    public:
        ImportDeclarationNode() = delete;

        ImportDeclarationNode(ImportPathItem&& paths, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const ImportPathItem& getNamePartsListWithAliases() const noexcept;
    };
} // namespace vnlc
