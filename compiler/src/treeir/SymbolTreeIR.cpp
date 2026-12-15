#include "SymbolTreeIR.hpp"
#include <utility>

namespace vnlc {
    SymbolTreeIR::SymbolTreeIR(Tag tag, std::string&& name) noexcept : TreeIR(tag), name(std::move(name)) {}

    std::string_view SymbolTreeIR::getName() const noexcept {
        return name;
    }

    RegularSymbolTreeIR::RegularSymbolTreeIR(std::string&& name, const ScopeTreeIR* scope) noexcept : SymbolTreeIR(Tag::REGULAR_SYMBOL, std::move(name)), scope(scope) {}

    const ScopeTreeIR* RegularSymbolTreeIR::getScope() const noexcept {
        return scope;
    }

    FunctionSymbolTreeIR::FunctionSymbolTreeIR(std::string&& name) noexcept : SymbolTreeIR(Tag::FUNCTION_SYMBOL, std::move(name)) {}

    const std::vector<const RegularSymbolTreeIR*>& FunctionSymbolTreeIR::getOverloadings() const noexcept {
        return overloadings;
    }

    void FunctionSymbolTreeIR::addOverloading(const RegularSymbolTreeIR& overloading) {
        overloadings.push_back(&overloading);
    }
} // namespace vnlc
