#include "DeclarationNode.hpp"
#include "ast/TypeAnnotationNode.hpp"
#include "common/Enums.hpp"
#include <memory>

namespace vnlc {
    DeclarationNode::DeclarationNode(
        Tag tag,
        AccessModifier accessModifier,
        std::unique_ptr<IdentifierNode>&& name,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc,
        std::vector<MetadataItem>&& metadataItems
    ) noexcept
        : AstNode(tag, firstTokenLoc, lastTokenLoc),
          accessModifier(accessModifier),
          name(std::move(name)),
          metadataItems(std::move(metadataItems)) {}

    AccessModifier DeclarationNode::getAccessModifier() const noexcept {
        return accessModifier;
    }

    const IdentifierNode& DeclarationNode::getName() const noexcept {
        return *name;
    }

    const std::vector<MetadataItem>& DeclarationNode::getMetadataItems() const noexcept {
        return metadataItems;
    }

    ValueDeclarationNode::ValueDeclarationNode(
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
    ) noexcept
        : DeclarationNode(Tag::VALUE_DECLARATION, accessModifier, std::move(name), firstTokenLoc, lastTokenLoc, std::move(metadataItems)),
          kind(kind),
          context(context),
          type(std::move(type)),
          initializer(std::move(initializer)),
          includeTryKeyword(includeTryKeyword) {}

    ValueKind ValueDeclarationNode::getKind() const noexcept {
        return kind;
    }

    Context ValueDeclarationNode::getContext() const noexcept {
        return context;
    }

    const TypeAnnotationNode* ValueDeclarationNode::getType() const noexcept {
        return type.get();
    }

    const ExpressionNode* ValueDeclarationNode::getInitializer() const noexcept {
        return initializer.get();
    }

    bool ValueDeclarationNode::doesIncludeTryKeyword() const noexcept {
        return includeTryKeyword;
    }

    FunctionDeclarationNode::FunctionDeclarationNode(
        FunctionKind kind,
        Context context,
        AccessModifier accessModifier,
        FunctionReceiverKind receiverKind,
        bool includeOverrideKeyword,
        std::unique_ptr<IdentifierNode>&& name,
        std::vector<std::unique_ptr<ValueDeclarationNode>>&& parameters,
        std::unique_ptr<TypeAnnotationNode>&& returnType,
        std::unique_ptr<BlockStatementNode>&& body,
        std::vector<GenericParameterItem>&& genericParameters,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc,
        std::vector<MetadataItem>&& metadataItems
    ) noexcept
        : DeclarationNode(Tag::FUNCTION_DECLARATION, accessModifier, std::move(name), firstTokenLoc, lastTokenLoc, std::move(metadataItems)),
          kind(kind),
          context(context),
          receiverKind(receiverKind),
          includeOverrideKeyword(includeOverrideKeyword),
          parameters(std::move(parameters)),
          returnType(std::move(returnType)),
          body(std::move(body)),
          genericParameters(std::move(genericParameters)) {}

    FunctionKind FunctionDeclarationNode::getKind() const noexcept {
        return kind;
    }

    Context FunctionDeclarationNode::getContext() const noexcept {
        return context;
    }

    FunctionReceiverKind FunctionDeclarationNode::getReceiverKind() const noexcept {
        return receiverKind;
    }

    bool FunctionDeclarationNode::doesIncludeOverrideKeyword() const noexcept {
        return includeOverrideKeyword;
    }

    const std::vector<std::unique_ptr<ValueDeclarationNode>>& FunctionDeclarationNode::getParameters() const noexcept {
        return parameters;
    }

    const TypeAnnotationNode* FunctionDeclarationNode::getReturnType() const noexcept {
        return returnType.get();
    }

    const BlockStatementNode* FunctionDeclarationNode::getBody() const noexcept {
        return body.get();
    }

    const std::vector<GenericParameterItem>& FunctionDeclarationNode::getGenericParameters() const noexcept {
        return genericParameters;
    }

    TypeDeclarationNode::TypeDeclarationNode(
        Tag tag,
        std::vector<GenericParameterItem>&& genericParameters,
        AccessModifier accessModifier,
        std::unique_ptr<IdentifierNode>&& name,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc,
        std::vector<MetadataItem>&& metadataItems
    ) noexcept
        : DeclarationNode(tag, accessModifier, std::move(name), firstTokenLoc, lastTokenLoc, std::move(metadataItems)),
          genericParameters(std::move(genericParameters)) {}

    const std::vector<GenericParameterItem>& TypeDeclarationNode::getGenericParameters() const noexcept {
        return genericParameters;
    }

    StructDeclarationNode::StructDeclarationNode(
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
    ) noexcept
        : TypeDeclarationNode(Tag::STRUCT_DECLARATION, std::move(genericParameters), accessModifier, std::move(name), firstTokenLoc, lastTokenLoc, std::move(metadataItems)),
          implementedInterfaces(std::move(implementedInterfaces)),
          instanceProperties(std::move(instanceProperties)),
          instanceMethods(std::move(instanceMethods)),
          constructors(std::move(constructors)),
          operators(std::move(operators)),
          staticProperties(std::move(staticProperties)),
          staticMethods(std::move(staticMethods)) {}

    const std::vector<std::unique_ptr<TypeAnnotationNode>>& StructDeclarationNode::getImplementedInterfaces() const noexcept {
        return implementedInterfaces;
    }

    const std::vector<std::unique_ptr<ValueDeclarationNode>>& StructDeclarationNode::getInstanceProperties() const noexcept {
        return instanceProperties;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& StructDeclarationNode::getInstanceMethods() const noexcept {
        return instanceMethods;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& StructDeclarationNode::getConstructors() const noexcept {
        return constructors;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& StructDeclarationNode::getOperators() const noexcept {
        return operators;
    }

    const std::vector<std::unique_ptr<ValueDeclarationNode>>& StructDeclarationNode::getStaticProperties() const noexcept {
        return staticProperties;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& StructDeclarationNode::getStaticMethods() const noexcept {
        return staticMethods;
    }

    ClassDeclarationNode::ClassDeclarationNode(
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
    ) noexcept
        : TypeDeclarationNode(Tag::CLASS_DECLARATION, std::move(genericParameters), accessModifier, std::move(name), firstTokenLoc, lastTokenLoc, std::move(metadataItems)),
          final(final),
          baseClass(std::move(baseClass)),
          implementedInterfaces(std::move(implementedInterfaces)),
          instanceProperties(std::move(instanceProperties)),
          instanceMethods(std::move(instanceMethods)),
          constructors(std::move(constructors)),
          operators(std::move(operators)),
          staticProperties(std::move(staticProperties)),
          staticMethods(std::move(staticMethods)) {}

    bool ClassDeclarationNode::isFinal() const noexcept {
        return final;
    }

    const TypeAnnotationNode* ClassDeclarationNode::getBaseClass() const noexcept {
        return baseClass.get();
    }

    const std::vector<std::unique_ptr<TypeAnnotationNode>>& ClassDeclarationNode::getImplementedInterfaces() const noexcept {
        return implementedInterfaces;
    }

    const std::vector<std::unique_ptr<ValueDeclarationNode>>& ClassDeclarationNode::getInstanceProperties() const noexcept {
        return instanceProperties;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& ClassDeclarationNode::getInstanceMethods() const noexcept {
        return instanceMethods;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& ClassDeclarationNode::getConstructors() const noexcept {
        return constructors;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& ClassDeclarationNode::getOperators() const noexcept {
        return operators;
    }

    const std::vector<std::unique_ptr<ValueDeclarationNode>>& ClassDeclarationNode::getStaticProperties() const noexcept {
        return staticProperties;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& ClassDeclarationNode::getStaticMethods() const noexcept {
        return staticMethods;
    }

    InterfaceDeclarationNode::InterfaceDeclarationNode(
        AccessModifier accessModifier,
        std::unique_ptr<IdentifierNode>&& name,
        std::vector<std::unique_ptr<FunctionDeclarationNode>>&& methods,
        std::vector<std::unique_ptr<FunctionDeclarationNode>>&& operators,
        std::vector<GenericParameterItem>&& genericParameters,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc,
        std::vector<MetadataItem>&& metadataItems
    ) noexcept
        : TypeDeclarationNode(Tag::INTERFACE_DECLARATION, std::move(genericParameters), accessModifier, std::move(name), firstTokenLoc, lastTokenLoc, std::move(metadataItems)),
          methods(std::move(methods)),
          operators(std::move(operators)) {}

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& InterfaceDeclarationNode::getMethods() const noexcept {
        return methods;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& InterfaceDeclarationNode::getOperators() const noexcept {
        return operators;
    }

    EnumMemberDeclarationNode::EnumMemberDeclarationNode(
        std::unique_ptr<IdentifierNode>&& name,
        std::vector<std::unique_ptr<ValueDeclarationNode>>&& associatedValues,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc,
        std::vector<MetadataItem>&& metadataItems
    ) noexcept
        : TypeDeclarationNode(Tag::ENUM_MEMBER_DECLARATION, {}, AccessModifier::PUBLIC, std::move(name), firstTokenLoc, lastTokenLoc, std::move(metadataItems)),
          associatedValues(std::move(associatedValues)) {}

    const std::vector<std::unique_ptr<ValueDeclarationNode>>& EnumMemberDeclarationNode::getAssociatedValues() const noexcept {
        return associatedValues;
    }

    EnumDeclarationNode::EnumDeclarationNode(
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
    ) noexcept
        : TypeDeclarationNode(Tag::ENUM_DECLARATION, std::move(genericParameters), accessModifier, std::move(name), firstTokenLoc, lastTokenLoc, std::move(metadataItems)),
          members(std::move(members)),
          implementedInterfaces(std::move(implementedInterfaces)),
          instanceMethods(std::move(instanceMethods)),
          operators(std::move(operators)),
          staticProperties(std::move(staticProperties)),
          staticMethods(std::move(staticMethods)) {}

    const std::vector<std::unique_ptr<EnumMemberDeclarationNode>>& EnumDeclarationNode::getMembers() const noexcept {
        return members;
    }

    const std::vector<std::unique_ptr<TypeAnnotationNode>>& EnumDeclarationNode::getImplementedInterfaces() const noexcept {
        return implementedInterfaces;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& EnumDeclarationNode::getInstanceMethods() const noexcept {
        return instanceMethods;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& EnumDeclarationNode::getOperators() const noexcept {
        return operators;
    }

    const std::vector<std::unique_ptr<ValueDeclarationNode>>& EnumDeclarationNode::getStaticProperties() const noexcept {
        return staticProperties;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& EnumDeclarationNode::getStaticMethods() const noexcept {
        return staticMethods;
    }

    OpaqueDeclarationNode::OpaqueDeclarationNode(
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
    ) noexcept
        : TypeDeclarationNode(Tag::OPAQUE_DECLARATION, std::move(genericParameters), accessModifier, std::move(name), firstTokenLoc, lastTokenLoc, std::move(metadataItems)),
          baseOpaqueType(std::move(baseOpaqueType)),
          implementedInterfaces(std::move(implementedInterfaces)),
          instanceMethods(std::move(instanceMethods)),
          operators(std::move(operators)),
          staticMethods(std::move(staticMethods)) {}

    const TypeAnnotationNode* OpaqueDeclarationNode::getBaseOpaqueType() const noexcept {
        return baseOpaqueType.get();
    }

    const std::vector<std::unique_ptr<TypeAnnotationNode>>& OpaqueDeclarationNode::getImplementedInterfaces() const noexcept {
        return implementedInterfaces;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& OpaqueDeclarationNode::getInstanceMethods() const noexcept {
        return instanceMethods;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& OpaqueDeclarationNode::getOperators() const noexcept {
        return operators;
    }

    const std::vector<std::unique_ptr<FunctionDeclarationNode>>& OpaqueDeclarationNode::getStaticMethods() const noexcept {
        return staticMethods;
    }

    TypeAliasDeclarationNode::TypeAliasDeclarationNode(
        AccessModifier accessModifier,
        std::unique_ptr<IdentifierNode>&& name,
        std::unique_ptr<TypeAnnotationNode>&& originalType,
        std::vector<GenericParameterItem>&& genericParameters,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc,
        std::vector<MetadataItem>&& metadataItems
    ) noexcept
        : TypeDeclarationNode(Tag::TYPE_ALIAS_DECLARATION, std::move(genericParameters), accessModifier, std::move(name), firstTokenLoc, lastTokenLoc, std::move(metadataItems)),
          originalType(std::move(originalType)) {}

    const TypeAnnotationNode& TypeAliasDeclarationNode::getOriginalType() const noexcept {
        return *originalType;
    }

    ImportDeclarationNode::ImportDeclarationNode(ImportPathItem&& paths, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : DeclarationNode(Tag::IMPORT_DECLARATION, AccessModifier::PUBLIC, std::make_unique<IdentifierNode>("", firstTokenLoc, lastTokenLoc), firstTokenLoc, lastTokenLoc, {}),
          paths(std::move(paths)) {}

    const ImportPathItem& ImportDeclarationNode::getNamePartsListWithAliases() const noexcept {
        return paths;
    }
} // namespace vnlc
