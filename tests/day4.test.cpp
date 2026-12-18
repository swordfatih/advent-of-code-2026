#include <catch2/catch_test_macros.hpp>

import aoc.day4;
import std;

TEST_CASE("patterns", "[day4]")
{
    aoc::day4 handler;

    std::string only_b_pattern = "??b?????";
    auto        distinct_letters_for_only_b = handler.distinct_letters_in_barcode(only_b_pattern);

    std::string barcode = "o??v???y";
    auto        distinct_letters = handler.distinct_letters_in_barcode(barcode);

    std::vector<std::string> barcodes = {
        "rgbrgbrgbr",
        "?rv",
        "o??v???y",
        "??bg?v??",
        "??b?????",
        "???",
    };

    SECTION("distinct letters")
    {

        REQUIRE(distinct_letters_for_only_b.size() == 1);
        REQUIRE(distinct_letters_for_only_b.count('b') == 1);
        REQUIRE(distinct_letters_for_only_b['b'] == 2);
    }

    SECTION("get uncompleted pattern")
    {
        REQUIRE(handler.get_uncompleted_pattern(distinct_letters, 2) == "oy");
        REQUIRE(handler.get_uncompleted_pattern(distinct_letters, 3) == "vy?");
        REQUIRE(handler.get_uncompleted_pattern(distinct_letters, 4) == "o??y");
        REQUIRE(handler.get_uncompleted_pattern(distinct_letters, 5) == "o?yv?");
        REQUIRE(handler.get_uncompleted_pattern(distinct_letters_for_only_b, 1) == "b");
    }

    SECTION("minimum instructions for barcode")
    {
        REQUIRE(handler.minimum_instructions_for_barcode(barcode) == 5);
        REQUIRE(handler.minimum_instructions_for_barcode("??bg?v??") == 4);
        REQUIRE(handler.minimum_instructions_for_barcode("??b?????") == 1);
        REQUIRE(handler.minimum_instructions_for_barcode("????????") == 1);
        REQUIRE(handler.minimum_instructions_for_barcode("o?rg??r?") == 4);
        REQUIRE(handler.minimum_instructions_for_barcode("??") == 1);
        REQUIRE(handler.minimum_instructions_for_barcode("?o") == 1);
        REQUIRE(handler.minimum_instructions_for_barcode("?") == 1);
        REQUIRE(handler.minimum_instructions_for_barcode("rvb?") == 3);
        REQUIRE(handler.minimum_instructions_for_barcode("rvbg") == 4);
        REQUIRE(handler.minimum_instructions_for_barcode("rvbgsqdzd") == 9);
        REQUIRE(handler.minimum_instructions_for_barcode("") == 1);
        REQUIRE(handler.minimum_instructions_for_barcode("?rv") == 2);
        REQUIRE(handler.minimum_instructions_for_barcode("gyrr???o") == 8);
    }

    SECTION("duplicate letters")
    {
        REQUIRE(handler.normalized_letters_in_barcode("y??y?g", 2).size() == 3);
        REQUIRE(handler.minimum_instructions_for_barcode("y??y?g") == 3);
    }

    SECTION("end of barcode / unaligned pattern")
    {
        std::string barcode_with_end_pattern = "?????vvo";
        auto        distinct_letters_for_end_pattern = handler.distinct_letters_in_barcode(barcode_with_end_pattern);
        auto        normalized_letters_for_end_pattern = handler.normalized_letters_in_barcode(barcode_with_end_pattern, 3);
        REQUIRE(distinct_letters_for_end_pattern.size() == 2);
        REQUIRE(normalized_letters_for_end_pattern.size() == 3);
        REQUIRE(handler.get_uncompleted_pattern(normalized_letters_for_end_pattern, 3) == "vov");
        REQUIRE(handler.minimum_instructions_for_barcode("?????vvo") == 3);
    }

    SECTION("total instructions for barcode")
    {
        REQUIRE(handler.total_instructions(barcodes) == 16);
        REQUIRE(handler.total_instructions(handler.get_barcodes()) == 8078);
        REQUIRE(handler.minimum_instructions_for_barcode(handler.merge_barcodes(handler.get_barcodes())) == 1857);
    }
}
