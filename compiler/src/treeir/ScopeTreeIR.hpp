#pragma once

#include "common/Enums.hpp"
#include "common/SourceLocation.hpp"
#include "treeir/SymbolTreeIR.hpp"
#include "treeir/TreeIR.hpp"
#include <string_view>
#include <unordered_map>

namespace vnlc {
    class ScopeTreeIR : public TreeIR {
    private:
        Context context;
        const ScopeTreeIR* parent;                                   // nullptr if no parent scope
        std::unordered_map<std::string_view, SymbolTreeIR*> symbols; // empty if no symbol

    public:
        static constexpr Tag minTag = Tag::SCOPE;
        static constexpr Tag maxTag = Tag::SCOPE;

        ScopeTreeIR() = delete;

        ScopeTreeIR(Context context, const ScopeTreeIR* parent, const SourceLocation& location) noexcept;

        [[nodiscard]] Context getContext() const noexcept;
        [[nodiscard]] const ScopeTreeIR* getParent() const noexcept;
        [[nodiscard]] const std::unordered_map<std::string_view, SymbolTreeIR*>& getSymbols() const noexcept;

        [[nodiscard]] SymbolTreeIR* lookupLocal(std::string_view name) const;
        [[nodiscard]] SymbolTreeIR* lookup(std::string_view name) const;

        [[nodiscard]] bool addSymbol(SymbolTreeIR& symbol);
    };
} // namespace vnlc
