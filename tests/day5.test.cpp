#include <catch2/catch_test_macros.hpp>

import aoc.day5;
import std;

TEST_CASE("display", "[day5]")
{
    aoc::display display;

    SECTION("from integer")
    {
        display.from_integer(4234);
        REQUIRE(display.to_string() == "4234");
    }

    SECTION("octal")
    {
        display.from_integer(123);

        display.octal();
        REQUIRE(display.to_integer() == 173);

        display.octal();
        REQUIRE(display.to_integer() == 255);
    }
}

TEST_CASE("buttons", "[day5]")
{
    aoc::day5 handler;

    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [oct] [bksp]")) == 1);
    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [*9] [oct]")) == 121);
    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [9] [oct]")) == 143);
    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [9] [9]")) == 999);
    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [*9] [9]")) == 819);
    REQUIRE(handler.press_buttons(handler.load_buttons("[9] [oct] [9]")) == 119);
}

TEST_CASE("permutations example", "[day5]")
{
    aoc::day5 handler;

    auto&& buttons = handler.load_buttons("[9] [*9] [/2] [1->9] [oct] [bksp]");

    std::vector<std::vector<std::shared_ptr<aoc::button>>> permutations;
    handler.append_permutation(buttons, permutations, {}, 3);

    REQUIRE(permutations.size() == 259);
    REQUIRE(handler.run_all_permutations(permutations) == 4268);
}

TEST_CASE("unlimited permutations example", "[day5]")
{
    aoc::day5 handler;

    auto&& buttons = handler.load_buttons("[9] [*9] [/2] [1->9] [oct] [bksp]");

    std::vector<std::vector<std::shared_ptr<aoc::button>>> permutations;
    handler.append_permutation(buttons, permutations, {}, 50);

    REQUIRE(permutations.size() == 55987);
    REQUIRE(handler.run_all_permutations(permutations) == 35332647);
}

TEST_CASE("permutations", "[day5]")
{
    aoc::day5 handler;

    auto&& buttons = handler.load_buttons(handler.load_button_list());

    std::vector<std::vector<std::shared_ptr<aoc::button>>> permutations;
    handler.append_permutation(buttons, permutations, {}, 3);

    REQUIRE(permutations.size() == 820);
    REQUIRE(handler.run_all_permutations(permutations) == 20445);
}

TEST_CASE("unlimited permutations", "[day5]")
{
    aoc::day5 handler;

    auto&& buttons = handler.load_buttons(handler.load_button_list());

    std::vector<std::vector<std::shared_ptr<aoc::button>>> permutations;
    handler.append_permutation(buttons, permutations, {}, buttons.size());

    REQUIRE(permutations.size() == 362880);
    REQUIRE(handler.run_all_permutations(permutations) == 20445);
}

