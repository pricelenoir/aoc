#include <string>
#include <vector>
#include "util/registry.hpp"
#include "util/util.hpp"
using namespace std;

// ---- Day-specific solutions ----

// Bounds-checked lookup: anything off the grid counts as "no tree"
static bool isTree(const vector<string>& grid, int r, int c) {
    if (r < 0 || c < 0 || r >= (int)grid.size() || c >= (int)grid[r].size()) return false;
    return grid[r][c] == '#';
}

static string solvePart1(const string& input) {
    long numSquares {};
    std::vector<std::string> grid = util::splitLines(input);
    
    for (size_t row = 0; row < grid.size(); row++) {
        for (size_t col = 0; col < grid[0].size(); col++) {
            if (grid[row][col] == '#') {
                for (size_t k = col + 1; k < grid[0].size(); k++) {
                    int s = k - col; // Potential side length of square
                    if  (isTree(grid, row,     col + s) &&
                         isTree(grid, row + s, col)     &&
                         isTree(grid, row + s, col + s)) {
                        numSquares++;
                    }
                }
            }            
        }
    }
    return to_string(numSquares);
}

static string solvePart2(const string& input) {
    long numSquares {};
    std::vector<std::string> grid = util::splitLines(input);
    std::vector<std::pair<int, int>> treeLocations;
    
    // Determine locations of all trees
    for (size_t row = 0; row < grid.size(); row++) {
        for (size_t col = 0; col < grid[0].size(); col++) {
            if (grid[row][col] == '#') {
                treeLocations.push_back({row, col});
            }
        }
    }

    // Iterate over every pair of trees and check if square exists
    for (size_t i = 0; i < treeLocations.size(); i++) {
        for (size_t j = i+1; j < treeLocations.size(); j++) {
            int dr = treeLocations[j].first  - treeLocations[i].first;
            int dc = treeLocations[j].second - treeLocations[i].second;
            
            for (int side : {1, -1}) {
                int tr = -dc * side;
                int tc = dr * side;
                if (isTree(grid, treeLocations[i].first + tr, treeLocations[i].second + tc) &&
                    isTree(grid, treeLocations[j].first + tr, treeLocations[j].second + tc)) {
                    numSquares++;
                }
            }
        }
    }
    return to_string(numSquares / 4); // Each square is found once per edge
}

// ---- Auto-registration ----

REGISTER_SOLUTION(2026, 3, solvePart1, solvePart2);
