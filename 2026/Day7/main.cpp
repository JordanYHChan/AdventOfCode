#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <unordered_set>


using coordinate_t = std::pair<int, int>;
using locationMap_t = std::unordered_map<std::string, coordinate_t>;
using from_t = std::vector<std::pair<std::string, std::pair<int, int>>>;
using fromMap_t = std::unordered_map<std::string, from_t>;
using between_t = std::vector<std::pair<std::string, std::string>>;
using betweenMap_t = std::unordered_map<std::string, between_t>;
using away_t = std::vector<std::pair<std::string, std::string>>;
using awayMap_t = std::unordered_map<std::string, away_t>;
using locationSet_t = std::unordered_set<std::string>;


void add_location(locationMap_t& locations, const std::string& instruction)
{
    const std::string location = instruction.substr(0, instruction.find(" "));
    const int xStart = instruction.find(" is at ") + 7;
    const int xEnd = instruction.find(",");
    const int x = std::stoi(instruction.substr(xStart, xEnd-xStart));
    const int y = std::stoi(instruction.substr(xEnd+1));
    locations.insert({location, {x, y}});
}

void add_from_instruction(fromMap_t& fromInstructions, locationSet_t& pendingLocations, const std::string& instruction)
{
    const std::string location = instruction.substr(0, instruction.find(" "));
    const int xStart = instruction.find(" is ") + 4;
    const int xEnd = instruction.find(",");
    const int yEnd = instruction.find(" from ");
    const int x = std::stoi(instruction.substr(xStart, xEnd-xStart));
    const int y = std::stoi(instruction.substr(xEnd+1, yEnd-xEnd-1));
    const std::string referenceLocation = instruction.substr(yEnd+6);
    fromInstructions[location].push_back({referenceLocation, {x, y}});
    fromInstructions[referenceLocation].push_back({location, {-x, -y}});
    pendingLocations.insert(location);
    pendingLocations.insert(referenceLocation);
}

void add_between_instruction(betweenMap_t& betweenInstructions, awayMap_t& awayInstructions, locationSet_t& pendingLocations, const std::string& instruction)
{
    const std::string location = instruction.substr(0, instruction.find(" "));
    const int leftStart = instruction.find(" is between ") + 12;
    const int leftEnd = instruction.find(" and ");
    const std::string left = instruction.substr(leftStart, leftEnd-leftStart);
    const std::string right = instruction.substr(leftEnd+5);
    betweenInstructions[location].push_back({left, right});
    awayInstructions[right].push_back({left, location});
    awayInstructions[left].push_back({right, location});
    pendingLocations.insert(location);
    pendingLocations.insert(left);
    pendingLocations.insert(right);
}

bool locate_from(fromMap_t& fromInstructions, locationMap_t& locations, const std::string& location)
{
    const from_t from = fromInstructions.at(location);
    for (const auto& reference : from)
    {
        const std::string referenceLocation = reference.first;
        if (locations.find(referenceLocation) == locations.end())
        {
            continue;
        }
        const int referenceX = locations.at(referenceLocation).first;
        const int referenceY = locations.at(referenceLocation).second;
        const int x = reference.second.first;
        const int y = reference.second.second;
        locations.insert({location, {referenceX+x, referenceY+y}});
        return true;
    }
    return false;
}

bool locate_between(betweenMap_t& betweenInstructions, locationMap_t& locations, const std::string& location)
{
    const between_t between = betweenInstructions.at(location);
    for (const auto& reference : between)
    {
        const std::string left = reference.first;
        if (locations.find(left) == locations.end())
        {
            continue;
        }
        const std::string right = reference.second;
        if (locations.find(right) == locations.end())
        {
            continue;
        }
        const int x = (locations.at(left).first + locations.at(right).first) / 2;
        const int y = (locations.at(left).second + locations.at(right).second) / 2;
        locations.insert({location, {x, y}});
        return true;
    }
    return false;
}

bool locate_away(awayMap_t& awayInstructions, locationMap_t& locations, const std::string& location)
{
    const away_t away = awayInstructions.at(location);
    for (const auto& reference : away)
    {
        const std::string left = reference.first;
        if (locations.find(left) == locations.end())
        {
            continue;
        }
        const std::string right = reference.second;
        if (locations.find(right) == locations.end())
        {
            continue;
        }
        const int x =  2 * locations.at(right).first - locations.at(left).first;
        const int y = 2 * locations.at(right).second - locations.at(left).second;
        locations.insert({location, {x, y}});
        return true;
    }
    return false;
}

int main(int argc, char* argv[])
{
    std::ifstream inputFile(argv[1]);
    if (!inputFile.is_open())
    {
        return -1;
    }

    const std::string target = argv[2];
    locationMap_t locations = {};
    fromMap_t fromInstructions = {};
    betweenMap_t betweenInstructions = {};
    awayMap_t awayInstructions = {};
    locationSet_t pendingLocations = {};
    std::string instruction;
    while (std::getline(inputFile, instruction))
    {
        if (instruction.find("at") != std::string::npos)
        {
            add_location(locations, instruction);
            continue;
        }
        if (instruction.find("from") != std::string::npos)
        {
            add_from_instruction(fromInstructions, pendingLocations, instruction);
            continue;
        }
        if (instruction.find("between") != std::string::npos)
        {
            add_between_instruction(betweenInstructions, awayInstructions, pendingLocations, instruction);
            continue;
        }
        throw std::runtime_error("unrecognised location instruction");
    }
    inputFile.close();

    locationSet_t located = {};
    for (const auto& location : locations)
    {
        located.insert(location.first);
    }
    while (located.size() > 0)
    {
        located = {};
        for (const auto& location : pendingLocations)
        {
            if (fromInstructions.find(location) != fromInstructions.end())
            {
                if (locate_from(fromInstructions, locations, location))
                {
                    located.insert(location);
                    continue;
                }
            }
            if (betweenInstructions.find(location) != betweenInstructions.end())
            {
                if (locate_between(betweenInstructions, locations, location))
                {
                    located.insert(location);
                    continue;
                }
            }
            if (awayInstructions.find(location) != awayInstructions.end())
            {
                if (locate_away(awayInstructions, locations, location))
                {
                    located.insert(location);
                    continue;
                }
            }
        }
        for (const auto& location : located)
        {
            pendingLocations.erase(location);
        }
    }

    if (locations.find(target) != locations.end())
    {
        std::cout << target << " is at " << locations.at(target).first << "," << locations.at(target).second << std::endl;
    
    }
    else
    {
        std::cout << target << " not found." << std::endl;
    }

    return 0;
}
