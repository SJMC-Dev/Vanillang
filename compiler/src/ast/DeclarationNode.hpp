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
        std::unique_ptr<IdentifierNode> name;    // empty identifier string if not specified
        std::vector<MetadataItem> metadataItems; // empty if no metadata

    protected:
        DeclarationNode(
            Tag tag,
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

    public:
        static constexpr Tag minTag = Tag::DECLARATION;
        static constexpr Tag maxTag = Tag::IMPORT_DECLARATION;

        DeclarationNode() = delete;

        [[nodiscard]] AccessModifier getAccessModifier() const noexcept;
        [[nodiscard]] const IdentifierNode& getName() const noexcept;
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
        static constexpr Tag minTag = Tag::VALUE_DECLARATION;
        static constexpr Tag maxTag = Tag::VALUE_DECLARATION;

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
        static constexpr Tag minTag = Tag::FUNCTION_DECLARATION;
        static constexpr Tag maxTag = Tag::FUNCTION_DECLARATION;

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
            Tag tag,
            std::vector<GenericParameterItem>&& genericParameters,
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

    public:
        static constexpr Tag minTag = Tag::TYPE_DECLARATION;
        static constexpr Tag maxTag = Tag::TYPE_ALIAS_DECLARATION;

        TypeDeclarationNode() = delete;

        [[nodiscard]] const std::vector<GenericParameterItem>& getGenericParameters() const noexcept;
    };

    class StructDeclarationNode : public TypeDeclarationNode {
    private:
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces; // empty if no implemented interfaces

        std::vector<std::unique_ptr<ValueDeclarationNode>> instanceProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> constructors;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

        std::vector<std::unique_ptr<ValueDeclarationNode>> staticProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;

    public:
        static constexpr Tag minTag = Tag::STRUCT_DECLARATION;
        static constexpr Tag maxTag = Tag::STRUCT_DECLARATION;

        StructDeclarationNode() = delete;

        StructDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& instanceProperties,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& instanceMethods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& constructors,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& staticProperties,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& staticMethods,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getImplementedInterfaces() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<ValueDeclarationNode>>& getInstanceProperties() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getInstanceMethods() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getConstructors() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getOperators() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<ValueDeclarationNode>>& getStaticProperties() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getStaticMethods() const noexcept;
    };

    class ClassDeclarationNode : public TypeDeclarationNode {
    private:
        bool final;

        std::unique_ptr<TypeAnnotationNode> baseClass;                          // nullptr if no base class
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces; // empty if no implemented interfaces

        std::vector<std::unique_ptr<ValueDeclarationNode>> instanceProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> constructors;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

        std::vector<std::unique_ptr<ValueDeclarationNode>> staticProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;

    public:
        static constexpr Tag minTag = Tag::CLASS_DECLARATION;
        static constexpr Tag maxTag = Tag::CLASS_DECLARATION;

        ClassDeclarationNode() = delete;

        ClassDeclarationNode(
            AccessModifier accessModifier,
            bool final,
            std::unique_ptr<IdentifierNode>&& name,
            std::unique_ptr<TypeAnnotationNode>&& baseClass,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& instanceProperties,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& instanceMethods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& constructors,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& staticProperties,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& staticMethods,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] bool isFinal() const noexcept;
        [[nodiscard]] const TypeAnnotationNode* getBaseClass() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getImplementedInterfaces() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<ValueDeclarationNode>>& getInstanceProperties() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getInstanceMethods() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getConstructors() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getOperators() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<ValueDeclarationNode>>& getStaticProperties() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getStaticMethods() const noexcept;
    };

    class InterfaceDeclarationNode : public TypeDeclarationNode {
    private:
        std::vector<std::unique_ptr<FunctionDeclarationNode>> methods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

    public:
        static constexpr Tag minTag = Tag::INTERFACE_DECLARATION;
        static constexpr Tag maxTag = Tag::INTERFACE_DECLARATION;

        InterfaceDeclarationNode() = delete;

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

    class EnumMemberDeclarationNode : public TypeDeclarationNode {
    private:
        std::vector<std::unique_ptr<ValueDeclarationNode>> associatedValues;

    public:
        static constexpr Tag minTag = Tag::ENUM_MEMBER_DECLARATION;
        static constexpr Tag maxTag = Tag::ENUM_MEMBER_DECLARATION;

        EnumMemberDeclarationNode() = delete;

        EnumMemberDeclarationNode(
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
        std::vector<std::unique_ptr<EnumMemberDeclarationNode>> members;
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces;

        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

        std::vector<std::unique_ptr<ValueDeclarationNode>> staticProperties;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;

    public:
        static constexpr Tag minTag = Tag::ENUM_DECLARATION;
        static constexpr Tag maxTag = Tag::ENUM_DECLARATION;

        EnumDeclarationNode() = delete;

        EnumDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::vector<std::unique_ptr<EnumMemberDeclarationNode>>&& members,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& instanceMethods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<std::unique_ptr<ValueDeclarationNode>>&& staticProperties,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& staticMethods,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] const std::vector<std::unique_ptr<EnumMemberDeclarationNode>>& getMembers() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getImplementedInterfaces() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getInstanceMethods() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getOperators() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<ValueDeclarationNode>>& getStaticProperties() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getStaticMethods() const noexcept;
    };

    class OpaqueDeclarationNode : public TypeDeclarationNode {
    private:
        std::unique_ptr<TypeAnnotationNode> baseOpaqueType;                     // nullptr if no base type
        std::vector<std::unique_ptr<TypeAnnotationNode>> implementedInterfaces; // empty if no implemented interfaces

        std::vector<std::unique_ptr<FunctionDeclarationNode>> instanceMethods;
        std::vector<std::unique_ptr<FunctionDeclarationNode>> operators;

        std::vector<std::unique_ptr<FunctionDeclarationNode>> staticMethods;

    public:
        static constexpr Tag minTag = Tag::OPAQUE_DECLARATION;
        static constexpr Tag maxTag = Tag::OPAQUE_DECLARATION;

        OpaqueDeclarationNode() = delete;

        OpaqueDeclarationNode(
            AccessModifier accessModifier,
            std::unique_ptr<IdentifierNode>&& name,
            std::unique_ptr<TypeAnnotationNode>&& baseOpaqueType,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& implementedInterfaces,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& instanceMethods,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
            std::vector<std::unique_ptr<FunctionDeclarationNode>>&& staticMethods,
            std::vector<GenericParameterItem>&& genericParameters,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc,
            std::vector<MetadataItem>&& metadataItems
        ) noexcept;

        [[nodiscard]] const TypeAnnotationNode* getBaseOpaqueType() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getImplementedInterfaces() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getInstanceMethods() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getOperators() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<FunctionDeclarationNode>>& getStaticMethods() const noexcept;
    };

    class TypeAliasDeclarationNode : public TypeDeclarationNode {
    private:
        std::unique_ptr<TypeAnnotationNode> originalType;

    public:
        static constexpr Tag minTag = Tag::TYPE_ALIAS_DECLARATION;
        static constexpr Tag maxTag = Tag::TYPE_ALIAS_DECLARATION;

        TypeAliasDeclarationNode() = delete;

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
        static constexpr Tag minTag = Tag::IMPORT_DECLARATION;
        static constexpr Tag maxTag = Tag::IMPORT_DECLARATION;

        ImportDeclarationNode() = delete;

        ImportDeclarationNode(ImportPathItem&& paths, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const ImportPathItem& getNamePartsListWithAliases() const noexcept;
    };
} // namespace vnlc
