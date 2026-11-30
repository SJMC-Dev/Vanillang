#pragma once

#include "ast/AstNode.hpp"
#include "ast/IdentifierNode.hpp"
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace vnlc {
    class TypeAnnotationNode : public AstNode {
    private:
        bool questionMarkSuffix;

    protected:
        TypeAnnotationNode(bool questionMarkSuffix, const Token& firstToken, const Token& lastToken) noexcept;

    public:
        TypeAnnotationNode() = delete;

        [[nodiscard]] bool hasQuestionMarkSuffix() const noexcept;
        [[nodiscard]] std::string generateInternalNamePart() const;
    };

    class CustomizedTypeAnnotationNode : public TypeAnnotationNode {
    private:
        std::vector<std::unique_ptr<IdentifierNode>> nameParts;
        std::vector<std::unique_ptr<TypeAnnotationNode>> genericArguments;

    public:
        CustomizedTypeAnnotationNode() = delete;

        CustomizedTypeAnnotationNode(
            bool questionMarkSuffix,
            std::vector<std::unique_ptr<IdentifierNode>>&& nameParts,
            std::vector<std::unique_ptr<TypeAnnotationNode>>&& genericArguments,
            const Token& firstToken,
            const Token& lastToken
        ) noexcept;

        [[nodiscard]] const std::vector<std::unique_ptr<IdentifierNode>>& getNameParts() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<TypeAnnotationNode>>& getGenericArguments() const noexcept;
    };

    enum class PrimitiveTypeAnnotationKind : std::uint8_t {
        BYTE,
        UNSIGNED_BYTE,
        SHORT,
        UNSIGNED_SHORT,
        INT,
        UNSIGNED_INT,
        LONG,
        UNSIGNED_LONG,
        FLOAT,
        DOUBLE,
        BOOLEAN,
    };

    class PrimitiveTypeAnnotationNode : public TypeAnnotationNode {
    private:
        PrimitiveTypeAnnotationKind kind;

    public:
        PrimitiveTypeAnnotationNode() = delete;

        PrimitiveTypeAnnotationNode(PrimitiveTypeAnnotationKind kind, bool questionMarkSuffix, const Token& firstToken, const Token& lastToken) noexcept;

        [[nodiscard]] PrimitiveTypeAnnotationKind getKind() const noexcept;
        [[nodiscard]] std::string_view getPrimitiveTypeName() const noexcept;
    };

    class VoidTypeAnnotationNode : public TypeAnnotationNode {
    public:
        VoidTypeAnnotationNode() = delete;

        VoidTypeAnnotationNode(const Token& firstToken, const Token& lastToken) noexcept;
    };
} // namespace vnlc
