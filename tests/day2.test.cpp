#include <catch2/catch_test_macros.hpp>

import aoc.day2;
import std;

TEST_CASE("get distance", "[day2]")
{
    aoc::day2 handler;

    REQUIRE(handler.compute_distance("o") == 1);
    REQUIRE(handler.compute_distance("ob") == 4);
    REQUIRE(handler.compute_distance("obb") == 10);
    REQUIRE(handler.compute_distance("obbv") == 11);
    REQUIRE(handler.compute_distance("obbvb") == 16);
    REQUIRE(handler.compute_distance("roygbv") == 11);
    REQUIRE(handler.compute_distance("vbgyor") == 30);
    REQUIRE(handler.compute_distance("vvvvvv") == 35);
    REQUIRE(handler.compute_distance(handler.get_path()) == 3660);
}

TEST_CASE("rebuild path", "[day2]")
{
    aoc::day2 handler;

    REQUIRE(handler.rearrange("rybryb") == "rrbbyy");
    REQUIRE(handler.compute_distance(handler.rearrange("vrvbvg")) == 33);
    REQUIRE(handler.compute_distance(handler.rearrange("groovyyoyo")) == 55);
    REQUIRE(handler.compute_distance(handler.rearrange("roygbvroygbvroygbv")) == 103);
    REQUIRE(handler.compute_distance(handler.rearrange(handler.get_path())) == 6067);
}