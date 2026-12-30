#pragma once

#include "common/SourceLocation.hpp"
#include <concepts>
#include <cstdint>
#include <span>
#include <string_view>

namespace vnlc {
    class AstNode;
    class DeclarationTreeIr;
    class TreeIr;
    template <typename T>
    concept treeIr = std::derived_from<T, TreeIr>;

    class TreeIr {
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
        const TreeIr* parent; // nullptr if this is a module

        TreeIr(Tag tag, const SourceLocation& location, const TreeIr* parent);

    public:
        static constexpr Tag minTag = Tag::TREE_IR;
        static constexpr Tag maxTag = Tag::COMMAND_STATEMENT;

        template <treeIr To, treeIr From>
        static To* cast(From* from) noexcept;

        TreeIr(const TreeIr&) = delete;
        TreeIr(TreeIr&&) = delete;
        TreeIr& operator=(const TreeIr&) = delete;
        TreeIr& operator=(TreeIr&&) = delete;

        [[nodiscard]] const SourceLocation& locate() const noexcept;
        [[nodiscard]] const TreeIr* getParent() const noexcept;

        [[nodiscard]] virtual const AstNode& getAst() const noexcept = 0;

        [[nodiscard]] virtual std::span<const DeclarationTreeIr* const> lookupLocal(std::string_view name) const = 0;
        [[nodiscard]] virtual std::span<const DeclarationTreeIr* const> lookup(std::string_view name) const;

        virtual ~TreeIr() = default;
    };
} // namespace vnlc

#include "treeir/TreeIr.tpp"