#include "TreeIR.hpp"
#include "common/SourceLocation.hpp"
#include <span>
#include <string_view>

namespace vnlc {
    TreeIR::TreeIR(Tag tag, const SourceLocation& location, const TreeIR* parent) : tag(tag), location(location), parent(parent) {}

    const SourceLocation& TreeIR::locate() const noexcept {
        return location;
    }

    const TreeIR* TreeIR::getParent() const noexcept {
        return parent;
    }

    std::span<const DeclarationTreeIR* const> TreeIR::lookup(std::string_view name) const {
        if (const auto found = lookupLocal(name); !found.empty()) return found;
        if (!parent) return {};
        return parent->lookup(name);
    }
} // namespace vnlc