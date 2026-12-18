export module aoc.day4;

import std;
import aoc.file;

export namespace aoc
{

class day4
{
public:
    std::map<char, int> distinct_letters_in_barcode(const std::string& barcode)
    {
        std::map<char, int> chars;
        for(std::uint64_t i = 0; i < barcode.size(); ++i)
        {
            if(barcode[i] != '?')
            {
                chars[barcode[i]] = i;
            }
        }

        return chars;
    }

    std::set<std::pair<char, int>> normalized_letters_in_barcode(const std::string& barcode, std::uint64_t pattern_length)
    {
        std::set<std::pair<char, int>> normalized_letters;
        for(std::uint64_t i = 0; i < barcode.size(); ++i)
        {
            if(barcode[i] != '?')
            {
                normalized_letters.insert({barcode[i], i % pattern_length});
            }
        }

        return normalized_letters;
    }

    std::string get_uncompleted_pattern(const auto& letters, std::uint64_t pattern_length)
    {
        std::string pattern(pattern_length, '?');
        for(auto& [c, idx]: letters)
        {
            auto adjusted_index = idx % pattern_length;
            pattern[adjusted_index] = c;
        }

        return pattern;
    }

    std::uint64_t minimum_instructions_for_barcode(const std::string& barcode)
    {
        auto distinct_letters = distinct_letters_in_barcode(barcode);

        if(distinct_letters.size() == 0)
        {
            return 1;
        }

        // pattern is at least size of distinct letters
        for(std::uint64_t pattern_length = distinct_letters.size(); pattern_length < barcode.size(); ++pattern_length)
        {
            auto normalized_letters_for_barcode = normalized_letters_in_barcode(barcode, pattern_length);

            auto uncompleted_pattern = get_uncompleted_pattern(normalized_letters_for_barcode, pattern_length);
            auto normalized_letters_for_pattern = normalized_letters_in_barcode(uncompleted_pattern, pattern_length);
            auto distinct_letters_for_uncompleted_pattern = distinct_letters_in_barcode(uncompleted_pattern);

            if(normalized_letters_for_barcode.size() != normalized_letters_for_pattern.size())
            {
                continue;
            }

            if(distinct_letters_for_uncompleted_pattern.size() == distinct_letters.size())
            {
                return pattern_length;
            }
        }

        return barcode.size();
    }

    std::uint64_t total_instructions(const std::vector<std::string>& barcodes)
    {
        std::uint64_t total = 0;

        for(const auto& barcode: barcodes)
        {
            total += minimum_instructions_for_barcode(barcode);
        }

        return total;
    }

    std::vector<std::string> get_barcodes()
    {
        auto file = aoc::file(std::filesystem::path(PROJECT_SOURCE_DIR) / "inputs/day4.txt");

        std::vector<std::string> barcodes;
        for(auto&& line: file.read_line())
        {
            barcodes.push_back(line);
        }

        return barcodes;
    }

    std::string merge_barcodes(const std::vector<std::string>& barcodes)
    {
        std::string merged_barcode;

        for(const auto& barcode: barcodes)
        {
            merged_barcode += barcode;
        }

        return merged_barcode;
    }
};

} // namespace aoc