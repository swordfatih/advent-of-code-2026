#include <catch2/catch_test_macros.hpp>

import aoc.day3;
import std;

TEST_CASE("squares", "[day3]")
{
    aoc::day3 handler;

    aoc::grid_t grid = {
        {'#', '.', '.', '.', '#'},
        {'.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.'},
        {'#', '.', '.', '.', '#'},
    };

    SECTION("check squares")
    {
        REQUIRE(handler.check_square(grid, {4, 4}, 3) == false);
    }

    SECTION("total squares")
    {
        REQUIRE(handler.total_squares(grid) == 1);
    }

    SECTION("full grid")
    {
        REQUIRE(handler.total_squares(handler.get_grid()) == 364);
    }
}

TEST_CASE("rotated squares", "[day3]")
{
    aoc::day3 handler;

    aoc::grid_t grid = {
        {'.', '#', '.', '.', '.'},
        {'.', '.', '.', '.', '#'},
        {'.', '.', '.', '.', '.'},
        {'#', '.', '.', '.', '.'},
        {'.', '.', '.', '#', '.'},
    };

    SECTION("check tree")
    {
        REQUIRE(handler.is_tree(grid, {4, 3}) == true);
        REQUIRE(handler.is_tree(grid, {1, 4}) == true);
        REQUIRE(handler.is_tree(grid, {3, 0}) == true);
        REQUIRE(handler.is_tree(grid, {0, 1}) == true);
    }

    SECTION("check squares")
    {
        REQUIRE(handler.check_square(grid, {4, 4}, 4) == false);
        REQUIRE(handler.check_square(grid, {4, 4}, 4, 1) == true);
    }

    SECTION("count squares")
    {
        REQUIRE(handler.count_squares(grid, {4, 3}, true) == 1);
    }

    SECTION("total squares")
    {
        REQUIRE(handler.total_squares(grid, true) == 1);
    }

    SECTION("full grid")
    {
        REQUIRE(handler.total_squares(handler.get_grid(), true) == 1594);
    }
}
