#include "TypeAnnotationNode.hpp"
#include "common/Enums.hpp"
#include <utility>

namespace vnlc {
    TypeAnnotationNode::TypeAnnotationNode(Tag tag, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept : AstNode(tag, firstTokenLoc, lastTokenLoc) {}

    OptionalTypeAnnotationNode::OptionalTypeAnnotationNode(
        std::unique_ptr<TypeAnnotationNode>&& unwrappedType,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : TypeAnnotationNode(Tag::OPTIONAL_TYPE_ANNOTATION, firstTokenLoc, lastTokenLoc),
          unwrappedType(std::move(unwrappedType)) {}

    const TypeAnnotationNode& OptionalTypeAnnotationNode::getUnwrappedType() const noexcept {
        return *unwrappedType;
    }

    VoidTypeAnnotationNode::VoidTypeAnnotationNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : TypeAnnotationNode(Tag::VOID_TYPE_ANNOTATION, firstTokenLoc, lastTokenLoc) {}

    PrimitiveTypeAnnotationNode::PrimitiveTypeAnnotationNode(PrimitiveTypeKind kind, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept
        : TypeAnnotationNode(Tag::PRIMITIVE_TYPE_ANNOTATION, firstTokenLoc, lastTokenLoc),
          kind(kind) {}

    PrimitiveTypeKind PrimitiveTypeAnnotationNode::getKind() const noexcept {
        return kind;
    }

    FunctionTypeAnnotationNode::FunctionTypeAnnotationNode(
        std::vector<std::unique_ptr<TypeAnnotationNode>>&& parameterTypes,
        std::unique_ptr<TypeAnnotationNode>&& returnType,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : TypeAnnotationNode(Tag::FUNCTION_TYPE_ANNOTATION, firstTokenLoc, lastTokenLoc),
          parameterTypes(std::move(parameterTypes)),
          returnType(std::move(returnType)) {}

    const std::vector<std::unique_ptr<TypeAnnotationNode>>& FunctionTypeAnnotationNode::getParameterTypes() const noexcept {
        return parameterTypes;
    }

    const TypeAnnotationNode& FunctionTypeAnnotationNode::getReturnType() const noexcept {
        return *returnType;
    }

    CustomizedTypeAnnotationNode::CustomizedTypeAnnotationNode(
        std::vector<std::unique_ptr<IdentifierNode>>&& nameParts,
        std::vector<std::unique_ptr<TypeAnnotationNode>>&& genericArguments,
        const SourceLocation& firstTokenLoc,
        const SourceLocation& lastTokenLoc
    ) noexcept
        : TypeAnnotationNode(Tag::CUSTOMIZED_TYPE_ANNOTATION, firstTokenLoc, lastTokenLoc),
          nameParts(std::move(nameParts)),
          genericArguments(std::move(genericArguments)) {}

    const std::vector<std::unique_ptr<IdentifierNode>>& CustomizedTypeAnnotationNode::getNameParts() const noexcept {
        return nameParts;
    }

    const std::vector<std::unique_ptr<TypeAnnotationNode>>& CustomizedTypeAnnotationNode::getGenericArguments() const noexcept {
        return genericArguments;
    }
} // namespace vnlc
