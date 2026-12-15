#include <catch2/catch_test_macros.hpp>

import aoc.day1;
import std;

TEST_CASE("multiply inputs", "[day0]")
{
    aoc::day1 handler;

    SECTION("highest")
    {
        REQUIRE(handler.multiply_first(std::greater{}, 3) == 41573070);
    }

    SECTION("lowest")
    {
        REQUIRE(handler.multiply_first(std::less{}, 3) == 171338496);
    }
}

