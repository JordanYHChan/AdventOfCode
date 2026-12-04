#include <iostream>
#include <fstream>
#include <string>
#include <vector>

std::vector<std::array<int, 2>> get_tree_directions (const int & row, const int & col, const std::vector<std::string> & grid)
{
    std::vector<std::array<int, 2>> directions;

    for (auto row_distance = 0; (row + row_distance) != grid.size(); ++row_distance)
    {
        std::string right = grid[row + row_distance].substr(col);
        for (auto col_distance = 1; col_distance != right.size(); ++col_distance)
        {
            if (right[col_distance] != '#')
            {
                continue;
            }
            directions.push_back({row_distance, col_distance});
        }
    }

    return directions;
}
int check_tree_square (const int & row, const int & col, const std::array<int, 2> & direction, const std::vector<std::string> & grid)
{
    size_t rows = grid.size();
    size_t cols = grid[0].size();

    if ((row + direction[0] + direction[1]) >= rows)
    {
        return 0;
    }
    if ((col - direction[0] + direction[1]) < 0)
    {
        return 0;
    }
    if (grid[row + direction[0] + direction[1]][col - direction[0] + direction[1]] != '#')
    {
        return 0;
    }

    if ((row + direction[1]) >= rows)
    {
        return 0;
    }
    if ((col - direction[0]) < 0)
    {
        return 0;
    }
    if (grid[row + direction[1]][col - direction[0]] != '#')
    {
        return 0;
    }

    return 1;
}

int main (int argc, char* argv[])
{
    std::ifstream inputFile(argv[1]);
    if (!inputFile.is_open())
    {
        return -1;
    }

    std::vector<std::string> grid;
    std::string row;
    while (inputFile >> row)
    {
        grid.push_back(row);
    }

    int squares = 0;
    for (auto row = 0; row != grid.size(); ++row)
    {
        for (auto col = 0; col != grid[row].size(); ++col)
        {
            if (grid[row][col] != '#')
            {
                continue;
            }
            auto directions = get_tree_directions(row, col, grid);
            for (const auto& direction : directions)
            {
                squares += check_tree_square(row, col, direction, grid);
            }
        }
    }

    std::cout << squares << std::endl;

    return 0;
}
