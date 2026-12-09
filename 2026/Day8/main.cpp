#include <iostream>
#include <fstream>
#include <string>


char get_character(const std::string& password, long long index)
{
    if (index < password.size())
    {
        return password.at(index);
    }
    index -= (password.size() - 1);
    int step = 1;
    while (index > step)
    {
        index -= step;
        step += 1;
    }
    index = 2 * step - index - 1;
    return get_character(password, index);
}

int main(int argc, char* argv[])
{
    std::ifstream inputFile(argv[1]);
    if (!inputFile.is_open())
    {
        return -1;
    }
    std::string parameters;
    std::string password;
    long long start;
    int length;
    while (std::getline(inputFile, parameters))
    {
        if (parameters.find("Seed: ") != std::string::npos)
        {
            password = parameters.substr(6);
        }
        if (parameters.find("Password start: ") != std::string::npos)
        {
            start = std::stoi(parameters.substr(16)) + std::stoll(argv[2]) - 1;
        }
        if (parameters.find("Password length: ") != std::string::npos)
        {
            length = std::stoi(parameters.substr(17));
        }
    }
    for (long long index = start; index < start+length; ++index)
    {
        std::cout << get_character(password, index);
    }
    std::cout << std::endl;
    return 0;
}
