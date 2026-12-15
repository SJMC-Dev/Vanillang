#include "TypeTreeIR.hpp"
#include "common/Enums.hpp"
#include <utility>

namespace vnlc {
    TypeTreeIR::TypeTreeIR(Tag tag) noexcept : TreeIR(tag) {}

    PrimitiveTypeTreeIR::PrimitiveTypeTreeIR(PrimitiveTypeKind kind) noexcept : TypeTreeIR(Tag::PRIMITIVE_TYPE), kind(kind) {}

    PrimitiveTypeKind PrimitiveTypeTreeIR::getKind() const noexcept {
        return kind;
    }

    FunctionTypeTreeIR::FunctionTypeTreeIR(FunctionTypeKind kind, std::vector<const TypeTreeIR*>&& parameters, const TypeTreeIR* returnType) noexcept
        : TypeTreeIR(Tag::FUNCTION_TYPE),
          kind(kind),
          parameters(std::move(parameters)),
          returnType(returnType) {}

    FunctionTypeKind FunctionTypeTreeIR::getKind() const noexcept {
        return kind;
    }

    const std::vector<const TypeTreeIR*>& FunctionTypeTreeIR::getParameters() const noexcept {
        return parameters;
    }

    const TypeTreeIR* FunctionTypeTreeIR::getReturnType() const noexcept {
        return returnType;
    }

    CustomizedTypeTreeIR::CustomizedTypeTreeIR(CustomizedTypeKind kind, const SymbolTreeIR& symbol) noexcept : TypeTreeIR(Tag::CUSTOMIZED_TYPE), kind(kind), symbol(&symbol) {}

    CustomizedTypeKind CustomizedTypeTreeIR::getKind() const noexcept {
        return kind;
    }

    const SymbolTreeIR& CustomizedTypeTreeIR::getSymbol() const noexcept {
        return *symbol;
    }
} // namespace vnlc
