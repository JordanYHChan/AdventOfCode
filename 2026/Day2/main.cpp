#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>

int get_distance (char current, char next, std::string pattern="roygbv")
{
    int patternLength = static_cast<int>(pattern.size());
    int currentLocation = static_cast<int>(pattern.find(current));
    int nextLocation = static_cast<int>(pattern.find(next));
    int distance = nextLocation - currentLocation;
    if (distance > 0)
    {
        return distance;
    }
    return distance + patternLength;
}

int main (int argc, char* argv[])
{
    std::ifstream inputFile(argv[1]);
    if (!inputFile.is_open())
    {
        return -1;
    }

    std::string program;
    while (inputFile >> program)
    inputFile.close();

    char current = 'r';
    int distance = 0;
    std::unordered_map<char, int> counter;
    for (const auto& next : program)
    {
        distance += get_distance(current, next);
        current = next;
        counter[current] += 1;
    }
    std::cout << distance << std::endl;

    current = 'r';
    distance = 0;
    for (const auto& next : "rvbgyo")
    {
        if (counter.find(next) == counter.end())
        {
            continue;
        }
        distance += get_distance(current, next);
        distance += (counter[next] - 1) * 6;
        current = next;
    }
    std::cout << distance << std::endl;

    return 0;
}
