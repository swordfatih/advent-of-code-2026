export module aoc.day2;

import std;
import aoc.file;

export namespace aoc
{

class day2
{
public:
    std::uint64_t compute_distance(const std::string& path)
    {
        std::map<char, int> pattern = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
        std::uint64_t       total_distance = 0;
        std::uint64_t       previous_waypoint_position = 0;

        for(auto c: path)
        {
            std::uint64_t distance_to_next_waypoint = 0;
            std::uint64_t position = pattern[c];

            if(position <= previous_waypoint_position)
            {
                // we need to move to next pattern
                distance_to_next_waypoint += pattern.size() - previous_waypoint_position;
                distance_to_next_waypoint += position;
            }
            else
            {
                // we are in the same pattern
                distance_to_next_waypoint += position - previous_waypoint_position;
            }

            total_distance += distance_to_next_waypoint;
            previous_waypoint_position = position;
        }

        return total_distance;
    }

    std::string rearrange(std::string path)
    {
        std::map<char, int> pattern = {{'r', 0}, {'v', 1}, {'b', 2}, {'g', 3}, {'y', 4}, {'o', 5}};

        std::ranges::sort(path, [&pattern](char a, char b)
        {
            return pattern[a] < pattern[b];
        });

        return path;
    }

    std::string get_path()
    {
        return *aoc::file(std::filesystem::path(PROJECT_SOURCE_DIR) / "inputs/day2.txt").read_line().begin();
    }
};
} // namespace aoc