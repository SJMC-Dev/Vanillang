#pragma once

#include "ast/DeclarationNode.hpp"
#include "treeir/TreeIR.hpp"
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace vnlc {
    class DeclarationTreeIR : public TreeIR {
    private:
        const DeclarationNode* ast;
        const TreeIR* parent;
        std::vector<std::unique_ptr<DeclarationTreeIR>> declarations;                   // empty if no declaration
        std::unordered_map<std::string, std::vector<const DeclarationTreeIR*>> symbols; // empty if no symbol

    protected:
        DeclarationTreeIR(Tag tag, const DeclarationNode& ast, const TreeIR& parent) noexcept;

    public:
        static constexpr Tag minTag = Tag::DECLARATION;
        static constexpr Tag maxTag = Tag::DECLARATION;

        DeclarationTreeIR() = delete;

        [[nodiscard]] const DeclarationNode& getAST() const noexcept override;

        [[nodiscard]] const TreeIR& getParent() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<DeclarationTreeIR>>& getDeclarations() const noexcept;
        [[nodiscard]] const std::unordered_map<std::string, std::vector<const DeclarationTreeIR*>>& getSymbols() const noexcept;

        [[nodiscard]] std::span<const DeclarationTreeIR* const> lookupLocal(std::string_view name) const override;
        [[nodiscard]] std::span<const DeclarationTreeIR* const> lookup(std::string_view name) const override;

        DeclarationTreeIR& addDeclaration(std::unique_ptr<DeclarationTreeIR>&& declaration);
        void bindSymbol(std::string&& name, const DeclarationTreeIR& declaration);
    };
} // namespace vnlc
