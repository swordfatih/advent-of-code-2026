#include <catch2/catch_test_macros.hpp>

import aoc.file;
import std;

TEST_CASE("read line by line", "[file]")
{
    auto file = aoc::file(std::filesystem::path(PROJECT_SOURCE_DIR) / "inputs/day1.txt");

    size_t count = 0;
    for(auto&& line: file.read_line())
    {
        count++;
    }

    REQUIRE(count == 2015);
}

TEST_CASE("read lines", "[file]")
{
    auto file = aoc::file(std::filesystem::path(PROJECT_SOURCE_DIR) / "inputs/day1.txt");
    auto lines = file.read_lines();
    REQUIRE(lines.size() == 2015);
}
