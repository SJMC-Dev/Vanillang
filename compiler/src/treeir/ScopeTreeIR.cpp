#include "ScopeTreeIR.hpp"
#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include "treeir/SymbolTreeIR.hpp"

namespace vnlc {
    ScopeTreeIR::ScopeTreeIR(Context context, const ScopeTreeIR* parent, const SourceLocation& location) noexcept : TreeIR(Tag::SCOPE, location), context(context), parent(parent) {}

    Context ScopeTreeIR::getContext() const noexcept {
        return context;
    }

    const ScopeTreeIR* ScopeTreeIR::getParent() const noexcept {
        return parent;
    }

    const std::unordered_map<std::string_view, SymbolTreeIR*>& ScopeTreeIR::getSymbols() const noexcept {
        return symbols;
    }

    SymbolTreeIR* ScopeTreeIR::lookupLocal(std::string_view name) const {
        const auto found = symbols.find(name);
        return found != symbols.end() ? found->second : nullptr;
    }

    SymbolTreeIR* ScopeTreeIR::lookup(std::string_view name) const {
        for (const ScopeTreeIR* scope = this; scope; scope = scope->parent) {
            if (auto* symbol = scope->lookupLocal(name)) return symbol;
        }
        return nullptr;
    }

    bool ScopeTreeIR::addSymbol(SymbolTreeIR& symbol) {
        return symbols.try_emplace(symbol.getName(), &symbol).second;
    }
} // namespace vnlc
