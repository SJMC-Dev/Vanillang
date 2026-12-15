#pragma once

#include "common/SourceLocation.hpp"
#include <concepts>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace vnlc {
    class Scope;
    class Symbol;
    template <typename T>
    concept symbol = std::derived_from<T, Symbol>;

    class Symbol {
    private:
        std::string name;

    protected:
        enum class Tag : std::uint8_t {
            SYMBOL,
            REGULAR_SYMBOL,
            FUNCTION_SYMBOL,
        } tag;

        SourceLocation location;

        Symbol(Tag tag, std::string&& name, const SourceLocation& location) noexcept;

    public:
        static constexpr Tag minTag = Tag::SYMBOL;
        static constexpr Tag maxTag = Tag::FUNCTION_SYMBOL;

        template <symbol To, symbol From>
        [[nodiscard]] static To* cast(From* from) noexcept;

        Symbol() = delete;

        [[nodiscard]] std::string_view getName() const noexcept;
        [[nodiscard]] const SourceLocation& locate() const noexcept;

        virtual ~Symbol() = default;
    };

    class RegularSymbol : public Symbol {
    private:
        const Scope* scope; // nullptr if no associated scope

    public:
        static constexpr Tag minTag = Tag::REGULAR_SYMBOL;
        static constexpr Tag maxTag = Tag::REGULAR_SYMBOL;

        RegularSymbol() = delete;

        RegularSymbol(std::string&& name, const Scope* scope, const SourceLocation& location) noexcept;

        [[nodiscard]] const Scope* getScope() const noexcept;
    };

    class FunctionSymbol : public Symbol {
    private:
        std::vector<const RegularSymbol*> overloadings; // empty if no overloading

    public:
        static constexpr Tag minTag = Tag::FUNCTION_SYMBOL;
        static constexpr Tag maxTag = Tag::FUNCTION_SYMBOL;

        FunctionSymbol() = delete;

        FunctionSymbol(std::string&& name, const SourceLocation& location) noexcept;

        [[nodiscard]] const std::vector<const RegularSymbol*>& getOverloadings() const noexcept;

        void addOverloading(const RegularSymbol& overloading);
    };
} // namespace vnlc

#include "sema/Symbol.tpp"
