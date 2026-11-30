#include "TypeAnnotationNode.hpp"
#include "enum/Enum.hpp"
#include <utility>

namespace vnlc {
    TypeAnnotationNode::TypeAnnotationNode(const Token& firstToken, const Token& lastToken) noexcept : AstNode(firstToken, lastToken) {}

    OptionalTypeAnnotationNode::OptionalTypeAnnotationNode(std::unique_ptr<TypeAnnotationNode>&& unwrappedType, const Token& firstToken, const Token& lastToken) noexcept
        : TypeAnnotationNode(firstToken, lastToken),
          unwrappedType(std::move(unwrappedType)) {}

    const TypeAnnotationNode& OptionalTypeAnnotationNode::getUnwrappedType() const noexcept {
        return *unwrappedType;
    }

    VoidTypeAnnotationNode::VoidTypeAnnotationNode(const Token& firstToken, const Token& lastToken) noexcept : TypeAnnotationNode(firstToken, lastToken) {}

    AnyTypeAnnotationNode::AnyTypeAnnotationNode(const Token& firstToken, const Token& lastToken) noexcept : TypeAnnotationNode(firstToken, lastToken) {}

    PrimitiveTypeAnnotationNode::PrimitiveTypeAnnotationNode(PrimitiveTypeKind kind, const Token& firstToken, const Token& lastToken) noexcept
        : TypeAnnotationNode(firstToken, lastToken),
          kind(kind) {}

    PrimitiveTypeKind PrimitiveTypeAnnotationNode::getKind() const noexcept {
        return kind;
    }

    FunctionTypeAnnotationNode::FunctionTypeAnnotationNode(
        std::vector<std::unique_ptr<TypeAnnotationNode>>&& parameterTypes,
        std::unique_ptr<TypeAnnotationNode>&& returnType,
        const Token& firstToken,
        const Token& lastToken
    ) noexcept
        : TypeAnnotationNode(firstToken, lastToken),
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
        const Token& firstToken,
        const Token& lastToken
    ) noexcept
        : TypeAnnotationNode(firstToken, lastToken),
          nameParts(std::move(nameParts)),
          genericArguments(std::move(genericArguments)) {}

    const std::vector<std::unique_ptr<IdentifierNode>>& CustomizedTypeAnnotationNode::getNameParts() const noexcept {
        return nameParts;
    }

    const std::vector<std::unique_ptr<TypeAnnotationNode>>& CustomizedTypeAnnotationNode::getGenericArguments() const noexcept {
        return genericArguments;
    }
} // namespace vnlc
