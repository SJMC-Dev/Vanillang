#pragma once

#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include "treeir/SymbolTreeIR.hpp"
#include "treeir/TreeIR.hpp"
#include <vector>

namespace vnlc {
    class TypeTreeIR : public TreeIR {
    protected:
        TypeTreeIR(Tag tag, const SourceLocation& location) noexcept;

    public:
        static constexpr Tag minTag = Tag::TYPE;
        static constexpr Tag maxTag = Tag::CUSTOMIZED_TYPE;

        TypeTreeIR() = delete;
    };

    class PrimitiveTypeTreeIR : public TypeTreeIR {
    private:
        PrimitiveTypeKind kind;

    public:
        static constexpr Tag minTag = Tag::PRIMITIVE_TYPE;
        static constexpr Tag maxTag = Tag::PRIMITIVE_TYPE;

        PrimitiveTypeTreeIR() = delete;

        PrimitiveTypeTreeIR(PrimitiveTypeKind kind, const SourceLocation& location) noexcept;

        [[nodiscard]] PrimitiveTypeKind getKind() const noexcept;
    };

    class FunctionTypeTreeIR : public TypeTreeIR {
    private:
        FunctionTypeKind kind;
        std::vector<const TypeTreeIR*> parameters; // empty if no parameter
        const TypeTreeIR* returnType;              // nullptr if no return type

    public:
        static constexpr Tag minTag = Tag::FUNCTION_TYPE;
        static constexpr Tag maxTag = Tag::FUNCTION_TYPE;

        FunctionTypeTreeIR() = delete;

        FunctionTypeTreeIR(FunctionTypeKind kind, std::vector<const TypeTreeIR*>&& parameters, const TypeTreeIR* returnType, const SourceLocation& location) noexcept;

        [[nodiscard]] FunctionTypeKind getKind() const noexcept;
        [[nodiscard]] const std::vector<const TypeTreeIR*>& getParameters() const noexcept;
        [[nodiscard]] const TypeTreeIR* getReturnType() const noexcept;
    };

    class CustomizedTypeTreeIR : public TypeTreeIR {
    private:
        CustomizedTypeKind kind;
        const SymbolTreeIR* symbol;

    public:
        static constexpr Tag minTag = Tag::CUSTOMIZED_TYPE;
        static constexpr Tag maxTag = Tag::CUSTOMIZED_TYPE;

        CustomizedTypeTreeIR() = delete;

        CustomizedTypeTreeIR(CustomizedTypeKind kind, const SymbolTreeIR& symbol, const SourceLocation& location) noexcept;

        [[nodiscard]] CustomizedTypeKind getKind() const noexcept;
        [[nodiscard]] const SymbolTreeIR& getSymbol() const noexcept;
    };
} // namespace vnlc
