#pragma once

#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include "sema/Symbol.hpp"
#include <concepts>
#include <cstdint>
#include <vector>

namespace vnlc {
    class ResolvedType;
    template <typename T>
    concept resolvedType = std::derived_from<T, ResolvedType>;

    class ResolvedType {
    protected:
        enum class Tag : std::uint8_t {
            RESOLVED_TYPE,
            PRIMITIVE_TYPE,
            FUNCTION_TYPE,
            CUSTOMIZED_TYPE,
        } tag;

        SourceLocation location;

        ResolvedType(Tag tag, const SourceLocation& location) noexcept;

    public:
        static constexpr Tag minTag = Tag::RESOLVED_TYPE;
        static constexpr Tag maxTag = Tag::CUSTOMIZED_TYPE;

        template <resolvedType To, resolvedType From>
        [[nodiscard]] static To* cast(From* from) noexcept;

        ResolvedType() = delete;

        [[nodiscard]] const SourceLocation& locate() const noexcept;

        virtual ~ResolvedType() = default;
    };

    class PrimitiveType : public ResolvedType {
    private:
        PrimitiveTypeKind kind;

    public:
        static constexpr Tag minTag = Tag::PRIMITIVE_TYPE;
        static constexpr Tag maxTag = Tag::PRIMITIVE_TYPE;

        PrimitiveType() = delete;

        PrimitiveType(PrimitiveTypeKind kind, const SourceLocation& location) noexcept;

        [[nodiscard]] PrimitiveTypeKind getKind() const noexcept;
    };

    class FunctionType : public ResolvedType {
    private:
        FunctionTypeKind kind;
        std::vector<const ResolvedType*> parameters; // empty if no parameter
        const ResolvedType* returnType;              // nullptr if no return type

    public:
        static constexpr Tag minTag = Tag::FUNCTION_TYPE;
        static constexpr Tag maxTag = Tag::FUNCTION_TYPE;

        FunctionType() = delete;

        FunctionType(FunctionTypeKind kind, std::vector<const ResolvedType*>&& parameters, const ResolvedType* returnType, const SourceLocation& location) noexcept;

        [[nodiscard]] FunctionTypeKind getKind() const noexcept;
        [[nodiscard]] const std::vector<const ResolvedType*>& getParameters() const noexcept;
        [[nodiscard]] const ResolvedType* getReturnType() const noexcept;
    };

    class CustomizedType : public ResolvedType {
    private:
        CustomizedTypeKind kind;
        const Symbol* symbol;

    public:
        static constexpr Tag minTag = Tag::CUSTOMIZED_TYPE;
        static constexpr Tag maxTag = Tag::CUSTOMIZED_TYPE;

        CustomizedType() = delete;

        CustomizedType(CustomizedTypeKind kind, const Symbol& symbol, const SourceLocation& location) noexcept;

        [[nodiscard]] CustomizedTypeKind getKind() const noexcept;
        [[nodiscard]] const Symbol& getSymbol() const noexcept;
    };
} // namespace vnlc

#include "sema/ResolvedType.tpp"
