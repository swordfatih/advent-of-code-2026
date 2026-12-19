#include <catch2/catch_test_macros.hpp>

import aoc.day5;
import std;

TEST_CASE("buttons", "[day5]")
{
    aoc::day5 handler;

    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [oct] [bksp]")) == 1);
    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [*9] [oct]")) == 121);
    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [9]")) == 99);
    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [9] [oct]")) == 143);
    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [9] [9]")) == 999);
    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [*9] [9]")) == 819);
    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [oct] [9]")) == 119);
    REQUIRE(handler.press_buttons(handler.load_buttons("[bksp] [2] [9] [0->4] [*9] [/2] [oct] [*6] [1->9] [*6]"), 0, std::nullopt) == 55752);
    REQUIRE(handler.press_buttons(handler.load_buttons("[bksp] [2] [9] [0->4] [*9] [/2] [oct] [*6] [1->9] [*6]"), 0, 9999) == 9292);
}

TEST_CASE("permutations example", "[day5]")
{
    aoc::day5 handler;

    auto&& buttons = handler.load_buttons("[9] [*9] [/2] [1->9] [oct] [bksp]");
    REQUIRE(handler.explore_sequences(buttons, 3, std::nullopt) == 4268);
}

TEST_CASE("unlimited permutations example", "[day5]")
{
    aoc::day5 handler;

    auto&& buttons = handler.load_buttons("[9] [*9] [/2] [1->9] [oct] [bksp]");
    REQUIRE(handler.explore_sequences(buttons, std::nullopt, 9999) == 35332647);
}

TEST_CASE("permutations", "[day5]")
{
    aoc::day5 handler;

    auto&& buttons = handler.load_payload();
    REQUIRE(handler.explore_sequences(buttons, 3, std::nullopt) == 20445);
}

TEST_CASE("unlimited permutations", "[day5]")
{
    aoc::day5 handler;

    auto&& buttons = handler.load_payload();
    REQUIRE(handler.explore_sequences(buttons, std::nullopt, 9999) == 40091834);
}
