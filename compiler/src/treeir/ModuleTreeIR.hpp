#pragma once

#include "ast/ModuleNode.hpp"
#include "treeir/DeclarationTreeIR.hpp"
#include "treeir/TreeIR.hpp"
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace vnlc {
    class ModuleTreeIR : public TreeIR {
    private:
        const ModuleNode* ast;
        std::string fullName;
        std::vector<std::unique_ptr<DeclarationTreeIR>> declarations;                   // empty if no declaration
        std::unordered_map<std::string, std::vector<const DeclarationTreeIR*>> symbols; // empty if no symbol

    public:
        static constexpr Tag minTag = Tag::MODULE;
        static constexpr Tag maxTag = Tag::MODULE;

        ModuleTreeIR() = delete;

        explicit ModuleTreeIR(const ModuleNode& ast);

        [[nodiscard]] const ModuleNode& getAST() const noexcept override;

        [[nodiscard]] std::string_view getFullName() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<DeclarationTreeIR>>& getDeclarations() const noexcept;
        [[nodiscard]] const std::unordered_map<std::string, std::vector<const DeclarationTreeIR*>>& getSymbols() const noexcept;

        [[nodiscard]] std::span<const DeclarationTreeIR* const> lookupLocal(std::string_view name) const override;
        [[nodiscard]] std::span<const DeclarationTreeIR* const> lookup(std::string_view name) const override;

        DeclarationTreeIR& addDeclaration(std::unique_ptr<DeclarationTreeIR>&& declaration);
        void bindSymbol(std::string&& name, const DeclarationTreeIR& declaration);
    };
} // namespace vnlc
