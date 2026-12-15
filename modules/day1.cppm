export module aoc.day1;

import std;
import aoc.file;

export namespace aoc
{

class day1
{
public:
    using entry = std::pair<std::size_t, std::size_t>;

    day1()
    {
        auto file = aoc::file(std::filesystem::path(PROJECT_SOURCE_DIR) / "inputs/day1.txt");

        std::unordered_map<std::size_t, std::size_t> counts;
        for(auto&& line: file.read_line())
        {
            counts[std::stoull(line)]++;
        }

        m_entries = {counts.begin(), counts.end()};
    }

    std::size_t multiply_first(auto comparator, std::size_t count)
    {
        std::ranges::nth_element(m_entries, m_entries.begin() + count, comparator, &entry::second);

        auto top = m_entries | std::views::take(count) | std::views::keys;

        return std::ranges::fold_left(top, std::size_t{1}, std::multiplies{});
    }

private:
    std::vector<entry> m_entries;
};
} // namespace aoc