#include "Scope.hpp"
#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include "sema/Symbol.hpp"

namespace vnlc {
    Scope::Scope(Context context, const Scope* parent, const SourceLocation& location) noexcept : context(context), parent(parent), location(location) {}

    Context Scope::getContext() const noexcept {
        return context;
    }

    const Scope* Scope::getParent() const noexcept {
        return parent;
    }

    const std::unordered_map<std::string_view, Symbol*>& Scope::getSymbols() const noexcept {
        return symbols;
    }

    const SourceLocation& Scope::locate() const noexcept {
        return location;
    }

    Symbol* Scope::lookupLocal(std::string_view name) const {
        const auto found = symbols.find(name);
        return found != symbols.end() ? found->second : nullptr;
    }

    Symbol* Scope::lookup(std::string_view name) const {
        for (const Scope* scope = this; scope; scope = scope->parent) {
            if (auto* symbol = scope->lookupLocal(name)) return symbol;
        }
        return nullptr;
    }

    bool Scope::addSymbol(Symbol& symbol) {
        return symbols.try_emplace(symbol.getName(), &symbol).second;
    }
} // namespace vnlc
