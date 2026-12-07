#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <unordered_set>

using set_t = std::unordered_set<int>;
using vector_t = std::vector<int>;
using grid_t = std::vector<vector_t>;
using gridSetMap_t = std::unordered_map<int, set_t>;
using gridVectorMap_t = std::unordered_map<int, vector_t>;

set_t get_grid_map_corners(const gridSetMap_t& gridMap)
{
    set_t corners;
    for (const auto& pair : gridMap)
    {
        if (pair.second.size() > 2)
        {
            continue;
        }
        corners.insert(pair.first);
    }
    return corners;
}

void add_to_grid_map(gridSetMap_t& gridMap, int left, int right)
{
    gridMap[left].insert(right);
    gridMap[right].insert(left);
}

void remove_light_from_grid_map(gridSetMap_t& gridMap, int light)
{
    set_t connections = gridMap.at(light);
    for (const auto& connection : connections)
    {
        gridMap.at(connection).erase(light);
        gridMap.erase(light);
    }
}

void prune_grid_map(gridSetMap_t& gridMap)
{
    set_t corners = get_grid_map_corners(gridMap);
    for (const auto& corner : corners)
    {
        remove_light_from_grid_map(gridMap, corner);
    }
}

vector_t get_grid_map_row(gridSetMap_t& gridMap, int& first, int& second)
{
    vector_t row = {};
    int curr = first;
    int last = second;
    int temp = first;
    int orth;
    set_t currConnections;
    set_t tempConnections;
    set_t orthConnections;
    while (last != temp)
    {
        temp = last;
        currConnections = gridMap.at(curr);
        for (const auto& connection: currConnections)
        {
            if (connection != temp)
            {
                orth = connection;
            }
        }
        remove_light_from_grid_map(gridMap, curr);
        tempConnections = gridMap.at(temp);
        orthConnections = gridMap.at(orth);
        for (const auto& connection: tempConnections)
        {
            if (orthConnections.find(connection) == orthConnections.end())
            {
                last = connection;
            }
        }
        if (curr == first){first = orth;}
        if (curr == second){second = orth;}
        row.push_back(curr);
        curr = temp;
    }
    row.push_back(last);
    remove_light_from_grid_map(gridMap, last);
    return row;
}

vector_t get_grid_map_final_row(gridSetMap_t& gridMap, int curr)
{
    vector_t row = {curr};
    int next;
    while (gridMap.size() > 1)
    {
        next = *gridMap.at(curr).begin();
        row.push_back(next);
        remove_light_from_grid_map(gridMap, curr);
        curr = next;
    }
    return row;
}

grid_t build_grid(gridSetMap_t& gridMap)
{
    grid_t grid = {{}};
    vector_t row;
    set_t corners = get_grid_map_corners(gridMap);
    int first = *corners.begin();
    corners.erase(first);
    int second = *gridMap.at(first).begin();
    while (corners.find(first) == corners.end())
    {
        row = get_grid_map_row(gridMap, first, second);
        for (const auto& light : row)
        {
            grid.at(grid.size()-1).push_back(light);
        }
        grid.push_back({});
    }
    row = get_grid_map_final_row(gridMap, first);
    for (const auto& light : row)
    {
        grid.at(grid.size()-1).push_back(light);
    }
    return grid;
}

void parse_instruction(const std::string& instruction, gridSetMap_t& gridMap)
{
    int left = instruction.find('-');
    int right = instruction.find(',');
    int light = std::stoi(instruction.substr(0, left));
    int connection;
    while (right != std::string::npos)
    {
        connection = std::stoi(instruction.substr(left+1, right-left-1));
        add_to_grid_map(gridMap, light, connection);
        left = right;
        right = instruction.find(',', left+1);
    }
    connection = std::stoi(instruction.substr(left+1));
    add_to_grid_map(gridMap, light, connection);
}

vector_t get_light_grid_location(const grid_t& grid, int light)
{
    for (int row = 0; row < grid.size(); ++row)
    {
        for (int col = 0; col < grid.size(); ++col)
        {
            if (grid.at(row).at(col) == light)
            {
                return {row, col};
            }
        }
    }
    throw std::runtime_error("light not found in grid");
}

vector_t get_light_grid_coordinates(const grid_t& grid, const gridVectorMap_t& coordinates, int light)
{
    gridVectorMap_t locations = {
        {light, get_light_grid_location(grid, light)}
    };
    for (const auto& pair : coordinates)
    {
        locations.insert({pair.first, get_light_grid_location(grid, pair.first)});
    }
    double alpha_numerator = (locations.at(light).at(0)-locations.at(1).at(0))*(locations.at(3).at(1)-locations.at(1).at(1)) - (locations.at(light).at(1)-locations.at(1).at(1))*(locations.at(3).at(0)-locations.at(1).at(0));
    double alpha_denominator = (locations.at(2).at(0)-locations.at(1).at(0))*(locations.at(3).at(1)-locations.at(1).at(1)) - (locations.at(2).at(1)-locations.at(1).at(1))*(locations.at(3).at(0)-locations.at(1).at(0));
    double alpha = alpha_numerator/alpha_denominator;
    double beta_numerator = (locations.at(light).at(0)-locations.at(1).at(0))*(locations.at(2).at(1)-locations.at(1).at(1)) - (locations.at(light).at(1)-locations.at(1).at(1))*(locations.at(2).at(0)-locations.at(1).at(0));
    double beta_denominator = (locations.at(3).at(0)-locations.at(1).at(0))*(locations.at(2).at(1)-locations.at(1).at(1)) - (locations.at(3).at(1)-locations.at(1).at(1))*(locations.at(2).at(0)-locations.at(1).at(0));
    double beta = beta_numerator/beta_denominator;

    int x_coordinate = alpha*(coordinates.at(2).at(0)-coordinates.at(1).at(0))+beta*(coordinates.at(3).at(0)-coordinates.at(1).at(0))+coordinates.at(1).at(0);
    int y_coordinate = alpha*(coordinates.at(2).at(1)-coordinates.at(1).at(1))+beta*(coordinates.at(3).at(1)-coordinates.at(1).at(1))+coordinates.at(1).at(1);
    return {x_coordinate, y_coordinate};
}

int main (int argc, char* argv[])
{
    gridSetMap_t gridMap;
    grid_t grid;
    std::string instruction;
    std::ifstream inputFile(argv[1]);
    while (inputFile >> instruction)
    {
        parse_instruction(instruction, gridMap);
    }
    grid = build_grid(gridMap);
    int gridSize = grid.size();
    int midPoint = (gridSize-1)/2;
    std::cout << grid.at(midPoint).at(midPoint) << std::endl;

    gridVectorMap_t coordinates = {
        {1, {11, 20}},
        {2, {10, 22}},
        {3, {12, 20}},
    };
    vector_t light_coordinates = get_light_grid_coordinates(grid, coordinates, 7);
    std::cout << light_coordinates.at(0) << "," << light_coordinates.at(1) << std::endl;

    return 0;
}
