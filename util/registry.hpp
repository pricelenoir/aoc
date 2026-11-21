#pragma once
#include <string>
#include <map>
#include <functional>
#include <utility>

struct Solution {
    std::function<std::string(const std::string&)> part1;
    std::function<std::string(const std::string&)> part2;
};

// Global accessor
std::map<std::pair<int, int>, Solution>& getRegistry();

// Helper to register solutions
void registerSolution(int year, int day,
                      std::function<std::string(const std::string&)> part1,
                      std::function<std::string(const std::string&)> part2);

// Registers a solution at static-initialization time. Use once per solution file:
//   REGISTER_SOLUTION(2025, 5, solvePart1, solvePart2);
#define REGISTER_SOLUTION(year, day, p1, p2) \
    static const bool aocRegistered_##year##_##day = (registerSolution(year, day, p1, p2), true)
