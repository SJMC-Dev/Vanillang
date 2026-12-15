#include "TreeIR.hpp"
#include "common/SourceLocation.hpp"

namespace vnlc {
    TreeIR::TreeIR(Tag tag, const SourceLocation& location) : tag(tag), location(location) {}

    const SourceLocation& TreeIR::locate() const noexcept {
        return location;
    }
} // namespace vnlc