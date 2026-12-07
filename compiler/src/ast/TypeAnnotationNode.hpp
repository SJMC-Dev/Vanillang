#pragma once

#include "ast/AstNode.hpp"
#include "ast/IdentifierNode.hpp"
#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include <memory>
#include <vector>

namespace vnlc {
    class TypeAnnotationNode : public AstNode {
    protected:
        TypeAnnotationNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

    public:
        TypeAnnotationNode() = delete;
    };

    class OptionalTypeAnnotationNode : public TypeAnnotationNode {
    private:
        std::unique_ptr<TypeAnnotationNode> unwrappedType;

    public:
        OptionalTypeAnnotationNode() = delete;

        OptionalTypeAnnotationNode(std::unique_ptr<TypeAnnotationNode>&& unwrappedType, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] const TypeAnnotationNode& getUnwrappedType() const noexcept;
    };

    class VoidTypeAnnotationNode : public TypeAnnotationNode {
    public:
        VoidTypeAnnotationNode() = delete;

        VoidTypeAnnotationNode(const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;
    };

    class PrimitiveTypeAnnotationNode : public TypeAnnotationNode {
    private:
        PrimitiveTypeKind kind;

    public:
        PrimitiveTypeAnnotationNode() = delete;

        PrimitiveTypeAnnotationNode(PrimitiveTypeKind kind, const SourceLocation& firstTokenLoc, const SourceLocation& lastTokenLoc) noexcept;

        [[nodiscard]] PrimitiveTypeKind getKind() const noexcept;
    };

    class FunctionTypeAnnotationNode : public TypeAnnotationNode {
    private:
        std::vector<std::unique_ptr<TypeAnnotationNode>> parameterTypes; // empty if no parameter
        std::unique_ptr<TypeAnnotationNode> returnType;

    public:
        FunctionTypeAnnotationNode() = delete;

        FunctionTypeAnnotationNode(
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& parameterTypes,
            std::unique_ptr<TypeAnnotationNode>&& returnType,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getParameterTypes() const noexcept;
        [[nodiscard]] const TypeAnnotationNode& getReturnType() const noexcept;
    };

    class CustomizedTypeAnnotationNode : public TypeAnnotationNode {
    private:
        std::vector<std::unique_ptr<IdentifierNode>> nameParts;
        std::vector<std::unique_ptr<TypeAnnotationNode>> genericArguments; // empty if no generic argument

    public:
        CustomizedTypeAnnotationNode() = delete;

        CustomizedTypeAnnotationNode(
            std::vector<std::unique_ptr<IdentifierNode>>&& nameParts,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& genericArguments,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] const std::vector<std::unique_ptr<IdentifierNode>>& getNameParts() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getGenericArguments() const noexcept;
    };
} // namespace vnlc
