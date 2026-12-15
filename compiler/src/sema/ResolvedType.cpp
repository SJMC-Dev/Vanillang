#include "ResolvedType.hpp"
#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include <utility>

namespace vnlc {
    ResolvedType::ResolvedType(Tag tag, const SourceLocation& location) noexcept : tag(tag), location(location) {}

    const SourceLocation& ResolvedType::locate() const noexcept {
        return location;
    }

    PrimitiveType::PrimitiveType(PrimitiveTypeKind kind, const SourceLocation& location) noexcept : ResolvedType(Tag::PRIMITIVE_TYPE, location), kind(kind) {}

    PrimitiveTypeKind PrimitiveType::getKind() const noexcept {
        return kind;
    }

    FunctionType::FunctionType(FunctionTypeKind kind, std::vector<const ResolvedType*>&& parameters, const ResolvedType* returnType, const SourceLocation& location) noexcept
        : ResolvedType(Tag::FUNCTION_TYPE, location),
          kind(kind),
          parameters(std::move(parameters)),
          returnType(returnType) {}

    FunctionTypeKind FunctionType::getKind() const noexcept {
        return kind;
    }

    const std::vector<const ResolvedType*>& FunctionType::getParameters() const noexcept {
        return parameters;
    }

    const ResolvedType* FunctionType::getReturnType() const noexcept {
        return returnType;
    }

    CustomizedType::CustomizedType(CustomizedTypeKind kind, const Symbol& symbol, const SourceLocation& location) noexcept
        : ResolvedType(Tag::CUSTOMIZED_TYPE, location),
          kind(kind),
          symbol(&symbol) {}

    CustomizedTypeKind CustomizedType::getKind() const noexcept {
        return kind;
    }

    const Symbol& CustomizedType::getSymbol() const noexcept {
        return *symbol;
    }
} // namespace vnlc
