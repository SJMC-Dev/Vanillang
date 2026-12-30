#pragma once

#include "ast/ModuleNode.hpp"
#include "treeir/DeclarationTreeIr.hpp"
#include "treeir/TreeIr.hpp"
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace vnlc {
    class ModuleTreeIr : public TreeIr {
    private:
        const ModuleNode* ast;
        std::string fullName;
        std::vector<std::unique_ptr<DeclarationTreeIr>> declarations;                   // empty if no declaration
        std::unordered_map<std::string, std::vector<const DeclarationTreeIr*>> symbols; // empty if no symbol

    public:
        static constexpr Tag minTag = Tag::MODULE;
        static constexpr Tag maxTag = Tag::MODULE;

        ModuleTreeIr() = delete;

        explicit ModuleTreeIr(const ModuleNode& ast);

        [[nodiscard]] const ModuleNode& getAst() const noexcept override;

        [[nodiscard]] std::string_view getFullName() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<DeclarationTreeIr>>& getDeclarations() const noexcept;
        [[nodiscard]] const std::unordered_map<std::string, std::vector<const DeclarationTreeIr*>>& getSymbols() const noexcept;

        [[nodiscard]] std::span<const DeclarationTreeIr* const> lookupLocal(std::string_view name) const override;

        DeclarationTreeIr& addDeclaration(std::unique_ptr<DeclarationTreeIr>&& declaration);
        void bindSymbol(std::string&& name, const DeclarationTreeIr& declaration);
    };
} // namespace vnlc
