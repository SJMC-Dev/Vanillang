#pragma once

#include "ast/AstNode.hpp"
#include "ast/DeclarationNode.hpp"
#include "common/SourceLocation.hpp"
#include <memory>
#include <vector>

namespace vnlc {
    class ModuleNode : public AstNode {
    private:
        std::string name;
        std::string fullName;

        std::vector<std::unique_ptr<ImportDeclarationNode>> importDeclarations;
        std::vector<std::unique_ptr<DeclarationNode>> topIdentifierDeclarations;

    public:
        static constexpr Tag minTag = Tag::MODULE;
        static constexpr Tag maxTag = Tag::MODULE;

        ModuleNode() = delete;

        ModuleNode(
            std::string&& name,
            std::string&& fullName,
            std::vector<std::unique_ptr<ImportDeclarationNode>>&& importDeclarations,
            std::vector<std::unique_ptr<DeclarationNode>>&& topIdentifierDeclarations,
            const SourceLocation& firstTokenLoc,
            const SourceLocation& lastTokenLoc
        ) noexcept;

        [[nodiscard]] std::string_view getName() const noexcept;
        [[nodiscard]] std::string_view getFullName() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<ImportDeclarationNode>>& getImportDeclarations() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<DeclarationNode>>& getTopIdentifierDeclarations() const noexcept;
    };
} // namespace vnlc
