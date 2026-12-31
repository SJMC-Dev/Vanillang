#pragma once

#include "ast/DeclarationNode.hpp"
#include "treeir/TreeIr.hpp"
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace vnlc {
    class BlockStatementTreeIr;

    class DeclarationTreeIr : public TreeIr {
    private:
        const DeclarationNode* ast;
        std::vector<std::unique_ptr<DeclarationTreeIr>> declarations;                   // empty if no declaration
        std::unordered_map<std::string, std::vector<const DeclarationTreeIr*>> symbols; // empty if no symbol

    protected:
        DeclarationTreeIr(Tag tag, const DeclarationNode& ast, const TreeIr& parent) noexcept;

    public:
        static constexpr Tag minTag = Tag::DECLARATION;
        static constexpr Tag maxTag = Tag::FUNCTION_DECLARATION;

        DeclarationTreeIr() = delete;

        [[nodiscard]] const DeclarationNode& getAst() const noexcept override;

        [[nodiscard]] const std::vector<std::unique_ptr<DeclarationTreeIr>>& getDeclarations() const noexcept;
        [[nodiscard]] const std::unordered_map<std::string, std::vector<const DeclarationTreeIr*>>& getSymbols() const noexcept;

        [[nodiscard]] std::span<const DeclarationTreeIr* const> lookupLocal(std::string_view name) const override;

        DeclarationTreeIr& addDeclaration(std::unique_ptr<DeclarationTreeIr>&& declaration);
        void bindSymbol(std::string&& name, const DeclarationTreeIr& declaration);
    };

    class FunctionDeclarationTreeIr : public DeclarationTreeIr {
    private:
        std::unique_ptr<BlockStatementTreeIr> body; // nullptr if declared in an interface or not analyzed yet

    public:
        static constexpr Tag minTag = Tag::FUNCTION_DECLARATION;
        static constexpr Tag maxTag = Tag::FUNCTION_DECLARATION;

        FunctionDeclarationTreeIr() = delete;

        FunctionDeclarationTreeIr(const FunctionDeclarationNode& ast, const TreeIr& parent) noexcept;

        [[nodiscard]] const FunctionDeclarationNode& getAst() const noexcept override;

        [[nodiscard]] const BlockStatementTreeIr* getBody() const noexcept;

        void setBody(std::unique_ptr<BlockStatementTreeIr>&& body) noexcept;

        ~FunctionDeclarationTreeIr() override;
    };
} // namespace vnlc
