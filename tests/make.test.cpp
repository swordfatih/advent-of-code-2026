#include <catch2/catch_test_macros.hpp>

import std;

TEST_CASE("check compile definitions", "[make]")
{
    std::string filename = "advent-of-code-2026";
    auto source_dir = std::filesystem::path(PROJECT_SOURCE_DIR);
    REQUIRE(filename == source_dir.filename().string());
}
