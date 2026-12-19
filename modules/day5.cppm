export module aoc.day5;

import std;
import aoc.file;

export namespace aoc
{

class day5
{
public:
    std::uint64_t press_button(std::string button, const std::uint64_t& value, std::optional<std::uint64_t> max_display)
    {
        // strip []
        button.erase(0, 1);
        button.pop_back();

        std::uint64_t result = 0;

        if(button == "oct")
        {
            std::uint64_t op = value;
            std::uint64_t power = 1;
            while(op != 0)
            {
                auto pack = op & 7;
                op >>= 3;
                result += pack * power;
                power *= 10;
            }
        }
        else if(button == "bksp")
        {
            result = value / 10;
        }
        else if(button[0] == '/')
        {
            result = value / std::stoull(button.substr(1));
        }
        else if(button[0] == '*')
        {
            result = value * std::stoull(button.substr(1));
        }
        else if(auto pos = button.find("->"); pos != std::string::npos)
        {
            auto          from = std::stoull(button.substr(0, pos));
            auto          to = std::stoull(button.substr(pos + 2));
            std::uint64_t op = value;

            if(op == 0)
            {
                result = to;
            }

            std::uint64_t power = 1;
            while(op != 0)
            {
                std::uint64_t digit = op % 10;
                op /= 10;

                if(digit == from)
                {
                    digit = to;
                }

                result += digit * power;
                power *= 10;
            }
        }
        else
        {
            result = value * 10 + std::stoull(button);
        }

        if(max_display && result > *max_display)
        {
            return value;
        }

        return result;
    }

    std::uint64_t press_buttons(const std::vector<std::string>& buttons, std::uint64_t value = 0, std::optional<std::uint64_t> max_display = std::nullopt)
    {
        for(auto button: buttons)
        {
            value = press_button(button, value, max_display);
        }

        return value;
    }

    std::vector<std::string> load_payload()
    {
        auto list = *aoc::file(std::filesystem::path(PROJECT_SOURCE_DIR) / "inputs/day5.txt").read_line().begin();
        return load_buttons(list);
    }

    std::vector<std::string> load_buttons(const std::string& list)
    {
        std::stringstream ss(list);

        std::vector<std::string> buttons;

        std::string token;
        while(ss >> token)
        {
            buttons.push_back(token);
        }

        return buttons;
    }

    std::uint64_t explore_sequences(const std::vector<std::string>& buttons, std::optional<std::uint64_t> max_depth, std::optional<std::uint64_t> max_display)
    {
        std::queue<std::pair<std::uint64_t, std::uint64_t>> to_visit{{{0, 0}}};

        std::set<std::uint64_t> visited{{0}};

        std::uint64_t result = 0;
        while(!to_visit.empty())
        {
            auto [value, depth] = to_visit.front();
            to_visit.pop();

            if(max_depth && depth == *max_depth)
            {
                continue;
            }

            for(auto button: buttons)
            {
                auto next_value = press_button(button, value, max_display);

                if(visited.count(next_value) == 0)
                {
                    result += next_value;
                    visited.insert(next_value);
                    to_visit.push({next_value, depth + 1});
                }
            }
        }

        return result;
    }
};

} // namespace aoc