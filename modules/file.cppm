export module aoc.file;

import std;

export namespace aoc
{

class file
{
public:
    file(std::filesystem::path path) : m_path(path), m_file()
    {
        m_file.open(path.string());
    }

    ~file()
    {
        m_file.close();
    }

    std::generator<std::string> read_line()
    {
        std::string line;
        while(std::getline(m_file, line))
        {
            co_yield line;
        }

        co_return;
    }

    std::vector<std::string> read_lines()
    {
        std::vector<std::string> lines;
        for(const std::string&& line: read_line())
        {
            lines.emplace_back(line);
        }

        return lines;
    }

private:
    std::filesystem::path m_path;
    std::ifstream         m_file;
};

} // namespace aoc