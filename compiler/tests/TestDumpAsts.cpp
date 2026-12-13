#include "common/Core.hpp"
#include "session/Session.hpp"
#include <gtest/gtest.h>
#include <utility>

namespace vnlc {
    TEST(DumpAstsTest, RunPipeline) {
        Config config{ .mode = RunningMode::SYNTAX };
        Payload payload{ .modules = { { .root = VNLC_TEST_PACKAGE_DIR, .qualifiedName = "vnlctest.test_dump_asts" } } };

        Session session(std::move(config), std::move(payload));
        session.run();

        ASSERT_NO_THROW();
    }
} // namespace vnlc
