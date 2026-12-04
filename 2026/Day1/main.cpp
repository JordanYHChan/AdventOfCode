#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <string>

int main ()
{
    std::map<int, int> containerIDCounter;
    std::map<int, int> countCounter;
    std::set<int> topCounts;
    int maxAcceptedCountLength = 3;
    int result = 1;

    std::ifstream inputFile("2026/Day1/input.txt");

    if (!inputFile.is_open())
    {
        return -1;
    }

    int containerID;
    while (inputFile >> containerID)
    {
        countCounter[containerIDCounter[containerID]]--;
        containerIDCounter[containerID]++;
        countCounter[containerIDCounter[containerID]]++;
    }
    inputFile.close();

    int acceptedCountLength = 0;
    for (auto iter = countCounter.begin(); iter != countCounter.end(); ++iter)
    {
        if (iter->first == 0)
        {
            continue;
        }
        topCounts.insert(iter->first);
        acceptedCountLength = acceptedCountLength + iter->second;
        if (acceptedCountLength >= maxAcceptedCountLength)
        {
            break;
        }
    }

    for (const auto& pair : containerIDCounter)
    {
        if (topCounts.find(pair.second) != topCounts.end())
        {
            result = result * pair.first;
        }
    }

    std::cout << result << std::endl;

    return 0;
}
