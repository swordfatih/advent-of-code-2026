export module aoc.day3;

import std;
import aoc.file;

export namespace aoc
{

struct position
{
    std::uint64_t x, y;
};

using grid_t = std::vector<std::vector<char>>;

class day3
{
public:
    bool is_tree(const grid_t& grid, const position& pos)
    {
        return grid[pos.x][pos.y] == '#';
    }

    /* check if `pos` is the bottom right corner of a square for a given side length and for a given rotation amount */
    bool check_square(const grid_t& grid, const position& pos, std::uint64_t length, std::uint64_t rotation = 0)
    {
        if(pos.x < length || pos.y < length || length == 0 || pos.x >= grid.size() || pos.y >= grid.front().size())
        {
            return false;
        }

        return is_tree(grid, {pos.x, pos.y - rotation}) && is_tree(grid, {pos.x - length + rotation, pos.y}) && is_tree(grid, {pos.x - rotation, pos.y - length}) && is_tree(grid, {pos.x - length, pos.y - length + rotation});
    }

    /* count the number of squares `pos` is the bottom right corner of, by testing every length and every rotation */
    std::uint64_t count_squares(const grid_t& grid, const position& pos, bool check_rotations = false)
    {
        auto max_length = pos.x < pos.y ? pos.x : pos.y;
        auto space_on_right = grid.front().size() - pos.y;
        auto max_rotation = check_rotations ? space_on_right : 1;

        std::uint64_t count = 0;

        for(std::uint64_t length = 1; length <= max_length; ++length)
        {
            for(std::uint64_t rotation = 0; rotation < max_rotation; ++rotation)
            {
                count += check_square(grid, position{pos.x, pos.y + rotation}, length + rotation, rotation);
            }
        }

        return count;
    }

    std::uint64_t total_squares(const grid_t& grid, bool check_rotations = false)
    {
        std::uint64_t count = 0;
        for(std::uint64_t x = 0; x < grid.size(); ++x)
        {
            for(std::uint64_t y = 0; y < grid.front().size(); ++y)
            {
                auto pos = position{x, y};
                if(is_tree(grid, pos))
                {
                    count += count_squares(grid, pos, check_rotations);
                }
            }
        }

        return count;
    }

    grid_t get_grid()
    {
        auto file = aoc::file(std::filesystem::path(PROJECT_SOURCE_DIR) / "inputs/day3.txt");

        grid_t grid;

        for(auto&& line: file.read_line())
        {
            grid.emplace_back();
            for(auto c: line)
            {
                grid.back().push_back(c);
            }
        }

        return grid;
    }
};
} // namespace aoc