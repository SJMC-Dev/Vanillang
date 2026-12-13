#include "common/Core.hpp"
#include "session/Session.hpp"
#include <gtest/gtest.h>
#include <utility>

namespace vnlc {
    TEST(DumpTokensTest, RunPipeline) {
        Config config{ .mode = RunningMode::LEXEME };
        Payload payload{ .modules = { { .root = VNLC_TEST_PACKAGE_DIR, .qualifiedName = "vnlctest.test_dump_tokens" } } };

        Session session(std::move(config), std::move(payload));
        session.run();

        ASSERT_NO_THROW();
    }
} // namespace vnlc
