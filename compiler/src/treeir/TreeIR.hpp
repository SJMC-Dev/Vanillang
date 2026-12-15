#pragma once

#include <concepts>
#include <cstdint>

namespace vnlc {
    class TreeIR;
    template <typename T>
    concept treeIR = std::derived_from<T, TreeIR>;

    class TreeIR {
    protected:
        enum class Tag : std::uint8_t {
            TREE_IR,
            SCOPE,
            SYMBOL,
            REGULAR_SYMBOL,
            FUNCTION_SYMBOL,
            TYPE,
            PRIMITIVE_TYPE,
            FUNCTION_TYPE,
            CUSTOMIZED_TYPE,
        } tag;

        TreeIR(Tag tag);

    public:
        static constexpr Tag minTag = Tag::TREE_IR;
        static constexpr Tag maxTag = Tag::CUSTOMIZED_TYPE;

        template <treeIR To, treeIR From>
        static To* cast(From* from) noexcept;

        virtual ~TreeIR() = default;
    };
} // namespace vnlc