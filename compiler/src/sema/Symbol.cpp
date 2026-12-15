#include "Symbol.hpp"
#include "common/SourceLocation.hpp"
#include <utility>

namespace vnlc {
    Symbol::Symbol(Tag tag, std::string&& name, const SourceLocation& location) noexcept : name(std::move(name)), tag(tag), location(location) {}

    std::string_view Symbol::getName() const noexcept {
        return name;
    }

    const SourceLocation& Symbol::locate() const noexcept {
        return location;
    }

    RegularSymbol::RegularSymbol(std::string&& name, const Scope* scope, const SourceLocation& location) noexcept : Symbol(Tag::REGULAR_SYMBOL, std::move(name), location), scope(scope) {}

    const Scope* RegularSymbol::getScope() const noexcept {
        return scope;
    }

    FunctionSymbol::FunctionSymbol(std::string&& name, const SourceLocation& location) noexcept : Symbol(Tag::FUNCTION_SYMBOL, std::move(name), location) {}

    const std::vector<const RegularSymbol*>& FunctionSymbol::getOverloadings() const noexcept {
        return overloadings;
    }

    void FunctionSymbol::addOverloading(const RegularSymbol& overloading) {
        overloadings.push_back(&overloading);
    }
} // namespace vnlc
