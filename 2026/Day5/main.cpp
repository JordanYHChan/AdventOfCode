#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <functional>
#include <unordered_map>
#include <unordered_set>

using function_t = std::function<int(int)>;


int append(int value, int right)
{
    return 10 * value + right;
}

int multiply(int value, int right)
{
    return value * right;
}

int divide(int value, int right)
{
    return value / right;
}

int replace(int value, int left, int right)
{
    std::string newValue = "";
    char leftString = left + '0';
    char rightString = right + '0';

    for (char number : std::to_string(value))
    {
        if (number == leftString)
        {
            newValue += rightString;
            continue;
        }
        newValue += number;
    }

    return std::stoi(newValue);
}

int backspace(int value)
{
    return value / 10;
}

int octal(int value)
{
    std::stringstream ss;
    ss << std::oct << value;
    return std::stoi(ss.str());
}

function_t parse_function(const std::string& function)
{
    if (function == "[oct]")
    {
        return octal;
    }
    if (function == "[bksp]")
    {
        return backspace;
    }
    if (function.size() == 3)
    {
        int right = function[1] - '0';
        return std::bind(append, std::placeholders::_1, right);
    }
    if (function[1] == '*')
    {
        int right = function[2] - '0';
        return std::bind(multiply, std::placeholders::_1, right);
    }
    if (function[1] == '/')
    {
        int right = function[2] - '0';
        return std::bind(divide, std::placeholders::_1, right);
    }
    if (function[2] == '-')
    {
        int left = function[1] - '0';
        int right = function[4] - '0';
        return std::bind(replace, std::placeholders::_1, left, right);
    }
    throw std::runtime_error("unsupported function");
}

int main(int argc, char* argv[])
{
    std::vector<function_t> functions;
    std::string function;
    std::ifstream inputFile(argv[1]);
    while (inputFile >> function)
    {
        functions.push_back(parse_function(function));
    }

    std::unordered_map<int, std::unordered_set<int>> map = {{0, {0}}};
    std::unordered_set<int> seen = {0};
    int newValue;
    for (int iter = 0; iter < 20; ++iter)
    {
        for (const auto& value : map.at(iter))
        {
            map.insert({iter+1, {}});
            for (const auto& function : functions)
            {
                newValue = function(value);
                if (newValue / 10000 > 0)
                {
                    continue;
                }
                if (seen.find(newValue) != seen.end())
                {
                    continue;
                }
                map.at(iter+1).insert(newValue);
                seen.insert(newValue);
            }
        }
        if (map.at(iter+1).size() == 0)
        {
            break;
        }
    }

    int sum = 0;
    for (const auto& value : seen)
    {
        sum += value;
    }

    std::cout << sum << std::endl;
    return 0;
}
