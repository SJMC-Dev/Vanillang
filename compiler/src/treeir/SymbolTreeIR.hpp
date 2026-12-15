#pragma once

#include "common/SourceLocation.hpp"
#include "treeir/TreeIR.hpp"
#include <string>
#include <string_view>
#include <vector>

namespace vnlc {
    class ScopeTreeIR;

    class SymbolTreeIR : public TreeIR {
    private:
        std::string name;

    protected:
        SymbolTreeIR(Tag tag, std::string&& name, const SourceLocation& location) noexcept;

    public:
        static constexpr Tag minTag = Tag::SYMBOL;
        static constexpr Tag maxTag = Tag::FUNCTION_SYMBOL;

        SymbolTreeIR() = delete;

        [[nodiscard]] std::string_view getName() const noexcept;
    };

    class RegularSymbolTreeIR : public SymbolTreeIR {
    private:
        const ScopeTreeIR* scope; // nullptr if no associated scope

    public:
        static constexpr Tag minTag = Tag::REGULAR_SYMBOL;
        static constexpr Tag maxTag = Tag::REGULAR_SYMBOL;

        RegularSymbolTreeIR() = delete;

        RegularSymbolTreeIR(std::string&& name, const ScopeTreeIR* scope, const SourceLocation& location) noexcept;

        [[nodiscard]] const ScopeTreeIR* getScope() const noexcept;
    };

    class FunctionSymbolTreeIR : public SymbolTreeIR {
    private:
        std::vector<const RegularSymbolTreeIR*> overloadings; // empty if no overloading

    public:
        static constexpr Tag minTag = Tag::FUNCTION_SYMBOL;
        static constexpr Tag maxTag = Tag::FUNCTION_SYMBOL;

        FunctionSymbolTreeIR() = delete;

        FunctionSymbolTreeIR(std::string&& name, const SourceLocation& location) noexcept;

        [[nodiscard]] const std::vector<const RegularSymbolTreeIR*>& getOverloadings() const noexcept;

        void addOverloading(const RegularSymbolTreeIR& overloading);
    };
} // namespace vnlc
