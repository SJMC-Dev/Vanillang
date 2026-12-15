#include "TypeTreeIR.hpp"
#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include <utility>

namespace vnlc {
    TypeTreeIR::TypeTreeIR(Tag tag, const SourceLocation& location) noexcept : TreeIR(tag, location) {}

    PrimitiveTypeTreeIR::PrimitiveTypeTreeIR(PrimitiveTypeKind kind, const SourceLocation& location) noexcept : TypeTreeIR(Tag::PRIMITIVE_TYPE, location), kind(kind) {}

    PrimitiveTypeKind PrimitiveTypeTreeIR::getKind() const noexcept {
        return kind;
    }

    FunctionTypeTreeIR::FunctionTypeTreeIR(FunctionTypeKind kind, std::vector<const TypeTreeIR*>&& parameters, const TypeTreeIR* returnType, const SourceLocation& location) noexcept
        : TypeTreeIR(Tag::FUNCTION_TYPE, location),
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

    CustomizedTypeTreeIR::CustomizedTypeTreeIR(CustomizedTypeKind kind, const SymbolTreeIR& symbol, const SourceLocation& location) noexcept
        : TypeTreeIR(Tag::CUSTOMIZED_TYPE, location),
          kind(kind),
          symbol(&symbol) {}

    CustomizedTypeKind CustomizedTypeTreeIR::getKind() const noexcept {
        return kind;
    }

    const SymbolTreeIR& CustomizedTypeTreeIR::getSymbol() const noexcept {
        return *symbol;
    }
} // namespace vnlc
