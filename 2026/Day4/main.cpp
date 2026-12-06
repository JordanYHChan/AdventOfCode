#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

using colorPositions_t = std::vector<int>;
using colorPositionsMap_t = std::unordered_map<char, colorPositions_t>;
using colorInstructionsMap_t = std::unordered_map<int, char>;

colorPositionsMap_t get_color_map(const std::string& barcode)
{
    colorPositionsMap_t counter = {
        {'r', {}},
        {'o', {}},
        {'y', {}},
        {'g', {}},
        {'b', {}},
        {'v', {}},
    };

    for (int index = 0; index < barcode.size(); ++index)
    {
        if (barcode.at(index) == '?') {continue;}
        counter.at(barcode.at(index)).push_back(index);
    }

    return counter;
}

bool check_instruction_length(const colorPositionsMap_t& positionsMap, int length)
{
    colorInstructionsMap_t instructionsMap;

    for (const auto& pair : positionsMap)
    {
        for (int index : pair.second)
        {
            int instructionIndex = index % length;
            if (instructionsMap.find(instructionIndex) == instructionsMap.end())
            {
                instructionsMap.insert({instructionIndex, pair.first});
                continue;
            }
            if (instructionsMap.at(instructionIndex) != pair.first)
            {
                return false;
            }
        }
    }
    return true;
}

int get_shortest_instruction(const colorPositionsMap_t& positionsMap, int maxLength)
{
    for (int length = 1; length < maxLength; ++length)
    {
        if (check_instruction_length(positionsMap, length))
        {
            return length;
        }
    }
    return maxLength;
}

int main(int argc, char* argv[])
{
    int instructions = 0;
    std::string barcode;
    std::string longBarcode = "";
    std::ifstream inputFile(argv[1]);
    while (inputFile >> barcode)
    {
        instructions += get_shortest_instruction(get_color_map(barcode), barcode.size());
        longBarcode += barcode;
    }

    std::cout << instructions << std::endl;
    std::cout << get_shortest_instruction(get_color_map(longBarcode), longBarcode.size()) << std::endl;
    return 0;
}
