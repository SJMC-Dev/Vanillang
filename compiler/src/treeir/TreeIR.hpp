#pragma once

#include "common/SourceLocation.hpp"
#include <concepts>
#include <cstdint>
#include <span>
#include <string_view>

namespace vnlc {
    class ASTNode;
    class DeclarationTreeIR;
    class TreeIR;
    template <typename T>
    concept treeIR = std::derived_from<T, TreeIR>;

    class TreeIR {
    protected:
        enum class Tag : std::uint8_t {
            TREE_IR,
            MODULE,
            DECLARATION,
            FUNCTION_DECLARATION,
            STATEMENT,
            BLOCK_STATEMENT,
            COMMAND_STATEMENT,
        } tag;

        SourceLocation location;
        const TreeIR* parent; // nullptr if this is a module

        TreeIR(Tag tag, const SourceLocation& location, const TreeIR* parent);

    public:
        static constexpr Tag minTag = Tag::TREE_IR;
        static constexpr Tag maxTag = Tag::COMMAND_STATEMENT;

        template <treeIR To, treeIR From>
        static To* cast(From* from) noexcept;

        TreeIR(const TreeIR&) = delete;
        TreeIR(TreeIR&&) = delete;
        TreeIR& operator=(const TreeIR&) = delete;
        TreeIR& operator=(TreeIR&&) = delete;

        [[nodiscard]] const SourceLocation& locate() const noexcept;
        [[nodiscard]] const TreeIR* getParent() const noexcept;

        [[nodiscard]] virtual const ASTNode& getAST() const noexcept = 0;

        [[nodiscard]] virtual std::span<const DeclarationTreeIR* const> lookupLocal(std::string_view name) const = 0;
        [[nodiscard]] virtual std::span<const DeclarationTreeIR* const> lookup(std::string_view name) const;

        virtual ~TreeIR() = default;
    };
} // namespace vnlc

#include "treeir/TreeIR.tpp"