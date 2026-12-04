#include <climits>
#include <string>
#include "util/registry.hpp"
#include "util/util.hpp"
#include <unordered_map>
#include <utility>
using namespace std;

// ---- Day-specific solutions ----

static string solvePart1(const string& input) {
    auto lines = util::split(input, '\n');
    std::unordered_map<std::string, int> mapCount;
    for (const auto& line : lines) {
        if (mapCount.find(line) != mapCount.end()) {
            mapCount[line]++;
        } else {
            mapCount.insert({line, 1});
        }
    }

    long long solution{};
    std::pair<std::string, int> first, second, third;
    for (const auto& i : mapCount) {
        if (i.second > first.second) {
            third = second;
            second = first;
            first = i;
        } else if (i.second > second.second) {
            third = second;
            second = i;
        } else if (i.second > third.second) {
            third = i;
        }
    }
    
    solution = std::stoi(first.first) * std::stoi(second.first) * std::stoi(third.first);
    return to_string(solution);
}

static string solvePart2(const string& input) {
    auto lines = util::split(input, '\n');
    std::unordered_map<std::string, int> mapCount;
    for (const auto& line : lines) {
        if (mapCount.find(line) != mapCount.end()) {
            mapCount[line]++;
        } else {
            mapCount.insert({line, 1});
        }
    }

    long long solution{};
    std::pair<std::string, int> first, second, third;
    first = second = third = {"", INT_MAX};
    for (const auto& i : mapCount) {
        if (i.second < first.second) {
            third = second;
            second = first;
            first = i;
        } else if (i.second < second.second) {
            third = second;
            second = i;
        } else if (i.second < third.second) {
            third = i;
        }
    }

    solution = std::stoi(first.first) * std::stoi(second.first) * std::stoi(third.first);
    return to_string(solution);
}

// ---- Auto-registration ----

REGISTER_SOLUTION(2026, 1, solvePart1, solvePart2);
