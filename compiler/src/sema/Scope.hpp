#pragma once

#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include "sema/Symbol.hpp"
#include <string_view>
#include <unordered_map>

namespace vnlc {
    class Scope {
    private:
        Context context;
        const Scope* parent;                                   // nullptr if no parent scope
        std::unordered_map<std::string_view, Symbol*> symbols; // empty if no symbol
        SourceLocation location;

    public:
        Scope() = delete;

        Scope(Context context, const Scope* parent, const SourceLocation& location) noexcept;

        [[nodiscard]] Context getContext() const noexcept;
        [[nodiscard]] const Scope* getParent() const noexcept;
        [[nodiscard]] const std::unordered_map<std::string_view, Symbol*>& getSymbols() const noexcept;
        [[nodiscard]] const SourceLocation& locate() const noexcept;

        [[nodiscard]] Symbol* lookupLocal(std::string_view name) const;
        [[nodiscard]] Symbol* lookup(std::string_view name) const;

        [[nodiscard]] bool addSymbol(Symbol& symbol);
    };
} // namespace vnlc
