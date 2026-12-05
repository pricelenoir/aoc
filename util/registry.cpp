#include "registry.hpp"
#include <cstdio>
#include <cstdlib>

std::map<std::pair<int, int>, Solution>& getRegistry() {
    static std::map<std::pair<int, int>, Solution> instance;
    return instance;
}

void registerSolution(int year, int day,
                      std::function<std::string(const std::string&)> part1,
                      std::function<std::string(const std::string&)> part2) {
    if (!getRegistry().emplace(std::make_pair(year, day), Solution{part1, part2}).second) {
        std::fprintf(stderr, "Duplicate registration for %d day %d\n", year, day);
        std::abort();
    }
}
