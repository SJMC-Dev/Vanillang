#include "TypeAnnotationNode.hpp"
#include "type/PrimitiveTypeNames.hpp"

namespace vnlc {
    TypeAnnotationNode::TypeAnnotationNode(bool questionMarkSuffix, const Token& firstToken, const Token& lastToken) noexcept
        : AstNode(firstToken, lastToken),
          questionMarkSuffix(questionMarkSuffix) {}

    bool TypeAnnotationNode::hasQuestionMarkSuffix() const noexcept {
        return questionMarkSuffix;
    }

    std::string TypeAnnotationNode::generateInternalNamePart() const {
        if (const auto* primitiveType = dynamic_cast<const PrimitiveTypeAnnotationNode*>(this)) {
            return std::string(primitiveType->getPrimitiveTypeName());
        }

        const auto* customizedType = dynamic_cast<const CustomizedTypeAnnotationNode*>(this);
        if (customizedType == nullptr) {
            return {};
        }

        std::string identifier;
        for (const auto& part : customizedType->getNameParts()) {
            identifier += std::string(part->getIdentifierString()) + ".";
        }

        if (identifier.ends_with(".")) {
            identifier.pop_back();
        }

        if (!customizedType->getGenericArguments().empty()) {
            identifier += ".-";
            for (const auto& genericArgument : customizedType->getGenericArguments()) {
                identifier += genericArgument->generateInternalNamePart() + "-";
            }
            identifier.pop_back();
            identifier += "-.";
        }

        return identifier;
    }

    CustomizedTypeAnnotationNode::CustomizedTypeAnnotationNode(
        bool questionMarkSuffix,
        std::vector<std::unique_ptr<IdentifierNode>>&& nameParts,
        std::vector<std::unique_ptr<TypeAnnotationNode>>&& genericArguments,
        const Token& firstToken,
        const Token& lastToken
    ) noexcept
        : TypeAnnotationNode(questionMarkSuffix, firstToken, lastToken),
          nameParts(std::move(nameParts)),
          genericArguments(std::move(genericArguments)) {}

    const std::vector<std::unique_ptr<IdentifierNode>>& CustomizedTypeAnnotationNode::getNameParts() const noexcept {
        return nameParts;
    }

    const std::vector<std::unique_ptr<TypeAnnotationNode>>& CustomizedTypeAnnotationNode::getGenericArguments() const noexcept {
        return genericArguments;
    }

    PrimitiveTypeAnnotationNode::PrimitiveTypeAnnotationNode(PrimitiveTypeAnnotationKind kind, bool questionMarkSuffix, const Token& firstToken, const Token& lastToken) noexcept
        : TypeAnnotationNode(questionMarkSuffix, firstToken, lastToken),
          kind(kind) {}

    PrimitiveTypeAnnotationKind PrimitiveTypeAnnotationNode::getKind() const noexcept {
        return kind;
    }

    std::string_view PrimitiveTypeAnnotationNode::getPrimitiveTypeName() const noexcept {
        switch (kind) {
            case PrimitiveTypeAnnotationKind::BYTE:
                return PrimitiveTypeNames::Byte;
            case PrimitiveTypeAnnotationKind::UNSIGNED_BYTE:
                return PrimitiveTypeNames::UnsignedByte;
            case PrimitiveTypeAnnotationKind::SHORT:
                return PrimitiveTypeNames::Short;
            case PrimitiveTypeAnnotationKind::UNSIGNED_SHORT:
                return PrimitiveTypeNames::UnsignedShort;
            case PrimitiveTypeAnnotationKind::INT:
                return PrimitiveTypeNames::Int;
            case PrimitiveTypeAnnotationKind::UNSIGNED_INT:
                return PrimitiveTypeNames::UnsignedInt;
            case PrimitiveTypeAnnotationKind::LONG:
                return PrimitiveTypeNames::Long;
            case PrimitiveTypeAnnotationKind::UNSIGNED_LONG:
                return PrimitiveTypeNames::UnsignedLong;
            case PrimitiveTypeAnnotationKind::FLOAT:
                return PrimitiveTypeNames::Float;
            case PrimitiveTypeAnnotationKind::DOUBLE:
                return PrimitiveTypeNames::Double;
            case PrimitiveTypeAnnotationKind::BOOLEAN:
                return PrimitiveTypeNames::Boolean;
        }
        return {};
    }

    VoidTypeAnnotationNode::VoidTypeAnnotationNode(const Token& firstToken, const Token& lastToken) noexcept : TypeAnnotationNode(false, firstToken, lastToken) {}
} // namespace vnlc
