FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(
    vnlctest_dump_tokens
    TestDumpTokens.cpp
)

add_executable(
    vnlctest_dump_asts
    TestDumpAsts.cpp
)

add_executable(
    vnlctest_dump_tree_irs
    TestDumpTreeIrs.cpp
)

target_include_directories(
    vnlctest_dump_tokens
    PRIVATE
    $<TARGET_PROPERTY:vnlc,SOURCE_DIR>
)

target_include_directories(
    vnlctest_dump_asts
    PRIVATE
    $<TARGET_PROPERTY:vnlc,SOURCE_DIR>
)

target_include_directories(
    vnlctest_dump_tree_irs
    PRIVATE
    $<TARGET_PROPERTY:vnlc,SOURCE_DIR>
)

target_link_libraries(
    vnlctest_dump_tokens
    PRIVATE
    vnlc
    GTest::gtest_main
)

target_link_libraries(
    vnlctest_dump_asts
    PRIVATE
    vnlc
    GTest::gtest_main
)

target_link_libraries(
    vnlctest_dump_tree_irs
    PRIVATE
    vnlc
    GTest::gtest_main
)

target_compile_definitions(
    vnlctest_dump_tokens
    PRIVATE
    VNLC_TEST_PACKAGE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/vnlctest"
)

target_compile_definitions(
    vnlctest_dump_asts
    PRIVATE
    VNLC_TEST_PACKAGE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/vnlctest"
)

target_compile_definitions(
    vnlctest_dump_tree_irs
    PRIVATE
    VNLC_TEST_PACKAGE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/vnlctest"
)

include(GoogleTest)
gtest_discover_tests(vnlctest_dump_tokens)
gtest_discover_tests(vnlctest_dump_asts)
gtest_discover_tests(vnlctest_dump_tree_irs)