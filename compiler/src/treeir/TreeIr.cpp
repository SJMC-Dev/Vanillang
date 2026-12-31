#include "TreeIr.hpp"
#include "common/SourceLocation.hpp"
#include <span>
#include <string_view>

namespace vnlc {
    TreeIr::TreeIr(Tag tag, const SourceLocation& location, const TreeIr* parent) : tag(tag), location(location), parent(parent) {}

    const SourceLocation& TreeIr::locate() const noexcept {
        return location;
    }

    const TreeIr* TreeIr::getParent() const noexcept {
        return parent;
    }

    std::span<const DeclarationTreeIr* const> TreeIr::lookup(std::string_view name) const {
        if (const auto found = lookupLocal(name); !found.empty()) return found;
        if (!parent) return {};
        return parent->lookup(name);
    }
} // namespace vnlc