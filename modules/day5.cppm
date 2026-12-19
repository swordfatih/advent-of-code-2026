export module aoc.day5;

import std;
import aoc.file;

export namespace aoc
{

class display
{
public:
    display() : m_digits({0})
    {
    }

    std::string to_string()
    {
        std::string value;
        for(auto digit: m_digits)
        {
            value = std::string{static_cast<char>('0' + digit)} + value;
        }

        return value;
    }

    void from_string(const std::string& value)
    {
        m_digits.clear();

        if(value.empty())
        {
            m_digits.push_back(0);
            return;
        }

        for(auto c: value)
        {
            m_digits.push_back(c - '0');
        }
    }

    std::uint64_t to_integer()
    {
        std::uint64_t value = 0;
        std::uint64_t power = 1;
        for(std::uint64_t i = 0; i < m_digits.size(); ++i)
        {
            value += m_digits[i] * power;
            power *= 10;
        }

        return value;
    }

    void from_integer(std::uint64_t value)
    {
        m_digits.clear();

        while(value != 0)
        {
            std::uint64_t digit = value % 10;
            value /= 10;

            m_digits.push_back(digit);
        }

        if(m_digits.empty())
        {
            m_digits.push_back(0);
        }
    }

    void append_digit(std::uint64_t digit)
    {
        if(m_digits.size() >= 4)
        {
            return;
        }

        if(to_integer() == 0)
        {
            m_digits.clear();
        }

        m_digits.push_front(digit);
    }

    void multiply(std::uint64_t value)
    {
        auto new_value = to_integer() * value;

        if(new_value <= 9999)
        {
            from_integer(new_value);
        }
    }

    void divide(std::uint64_t value)
    {
        from_integer(to_integer() / value);
    }

    void replace(std::uint64_t from, std::uint64_t to)
    {
        for(auto& digit: m_digits)
        {
            if(digit == from)
            {
                digit = to;
            }
        }
    }

    void octal()
    {
        auto value = to_integer();

        if(value == 0)
        {
            return;
        }

        std::deque<std::uint64_t> new_digits;
        while(value != 0)
        {
            auto pack = value & 7;
            value >>= 3;
            new_digits.push_back(pack);
        }

        if(new_digits.size() <= 4)
        {
            m_digits = new_digits;
        }
    }

    void backspace()
    {
        if(m_digits.size() == 1)
        {
            m_digits[0] = 0;
            return;
        }

        m_digits.pop_front();
    }

private:
    std::deque<std::uint64_t> m_digits;
};


class button
{
public:
    virtual void press(display& dis) = 0;
};

class append_button : public button
{
public:
    append_button(std::uint64_t value) : m_value(value) {}

    void press(display& dis)
    {
        dis.append_digit(m_value);
    }

private:
    std::uint64_t m_value;
};

class multiply_button : public button
{
public:
    multiply_button(std::uint64_t value) : m_value(value) {}

    void press(display& dis)
    {
        dis.multiply(m_value);
    }

private:
    std::uint64_t m_value;
};

class divide_button : public button
{
public:
    divide_button(std::uint64_t value) : m_value(value) {}

    void press(display& dis)
    {
        dis.divide(m_value);
    }

private:
    std::uint64_t m_value;
};

class replace_button : public button
{
public:
    replace_button(std::uint64_t from, std::uint64_t to) : m_from(from), m_to(to) {}

    void press(display& dis)
    {
        dis.replace(m_from, m_to);
    }

private:
    std::uint64_t m_from;
    std::uint64_t m_to;
};

class octal_button : public button
{
public:
    void press(display& dis)
    {
        dis.octal();
    }

private:
};

class backspace_button : public button
{
public:
    void press(display& dis)
    {
        dis.backspace();
    }

private:
};

std::shared_ptr<button> button_factory(std::string token)
{
    token.erase(0, 1);
    token.pop_back();

    if(token == "oct")
    {
        return std::shared_ptr<button>(new octal_button{});
    }
    else if(token == "bksp")
    {
        return std::shared_ptr<button>(new backspace_button{});
    }
    else if(token[0] == '/')
    {
        return std::shared_ptr<button>(new divide_button{std::stoull(token.substr(1))});
    }
    else if(token[0] == '*')
    {
        return std::shared_ptr<button>(new multiply_button{std::stoull(token.substr(1))});
    }
    else if(auto pos = token.find("->"); pos != std::string::npos)
    {
        auto from = std::stoull(token.substr(0, pos));
        auto to = std::stoull(token.substr(pos + 2));
        return std::shared_ptr<button>(new replace_button{from, to});
    }
    else
    {
        return std::shared_ptr<button>(new append_button{std::stoull(token)});
    }
}

class day5
{
public:
    std::string load_button_list()
    {
        return *aoc::file(std::filesystem::path(PROJECT_SOURCE_DIR) / "inputs/day5.txt").read_line().begin();
    }

    std::vector<std::shared_ptr<button>> load_buttons(const std::string& list)
    {
        std::stringstream ss(list);

        std::vector<std::shared_ptr<button>> buttons;

        std::string token;
        while(ss >> token)
        {
            auto button = button_factory(token);
            buttons.emplace_back(std::move(button));
        }

        return buttons;
    }

    void append_permutation(std::vector<std::shared_ptr<button>>& buttons, std::vector<std::vector<std::shared_ptr<button>>>& permutations, std::vector<std::shared_ptr<button>> permutation, std::uint64_t max)
    {
        permutations.push_back(permutation);

        if(permutation.size() >= max)
        {
            return;
        }

        for(auto&& button: buttons)
        {
            auto new_permutation = permutation;
            new_permutation.push_back(button);
            append_permutation(buttons, permutations, new_permutation, max);
        }
    }

    std::uint64_t press_buttons(const std::vector<std::shared_ptr<button>>& buttons)
    {
        display dis{};

        for(auto&& button: buttons)
        {
            button->press(dis);
        }

        return dis.to_integer();
    }

    std::uint64_t run_all_permutations(std::vector<std::vector<std::shared_ptr<aoc::button>>>& permutations)
    {
        std::set<std::uint64_t> numbers;
        std::uint64_t           total = 0;
        for(auto&& permutation: permutations)
        {
            auto number = press_buttons(permutation);

            if(numbers.count(number) == 0)
            {
                numbers.insert(number);
                total += number;
            }
        }

        return total;
    }
};

} // namespace aoc