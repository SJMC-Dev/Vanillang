#pragma once

#include "common/SourceLocation.hpp"
#include "treeir/TreeIR.hpp"
namespace vnlc {
    class DeclarationTreeIR : public TreeIR {
    protected:
        DeclarationTreeIR(Tag tag, SourceLocation);

    public:
    };
} // namespace vnlc