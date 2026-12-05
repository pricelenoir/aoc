#include <chrono>
#include <cstdio>
#include <iostream>
#include <string>
#include "util/registry.hpp"
#include "util/util.hpp"

using Clock = std::chrono::steady_clock;

static double elapsedMs(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

int main(int argc, char** argv) {
    int year = 0, day = 0;
    try {
        if (argc >= 3) {
            year = std::stoi(argv[1]);
            day  = std::stoi(argv[2]);
        }
    } catch (const std::exception&) {
        argc = 0;  // fall through to the usage message
    }

    if (argc < 3 || argc > 4) {
        std::cerr << "Usage: ./aoc <year> <day> [input-name]\n"
                  << "  input-name defaults to \"input\" (reads <year>/day<##>/input.txt);\n"
                  << "  e.g. \"example\" reads example.txt, \"example2\" reads example2.txt\n";
        return 1;
    }

    std::string inputName = argc == 4 ? argv[3] : "input";

    auto& reg = getRegistry();
    auto it = reg.find({year, day});

    if (it == reg.end()) {
        std::cerr << "Solution for " << year << " day " << day << " is not registered.\n";
        return 1;
    }

    char buf[16];
    std::snprintf(buf, sizeof(buf), "day%02d", day);
    std::string dayDir = std::to_string(year) + "/" + buf;
    std::string inputPath = dayDir + "/" + inputName + ".txt";

    std::string input = util::readFile(inputPath);

    if (input.empty()) {
        std::cerr << "Input file is missing or empty: " << inputPath << "\n";
        return 1;
    }

    const Solution& solution = it->second;

    std::cout << "=== Advent of Code " << year << " Day " << day;
    if (inputName != "input") std::cout << " (" << inputName << ")";
    std::cout << " ===\n\n";

    auto start = Clock::now();
    std::string answer1 = solution.part1(input);
    double ms1 = elapsedMs(start);
    std::cout << "Part 1: " << answer1 << "\n" << std::flush;

    start = Clock::now();
    std::string answer2 = solution.part2(input);
    double ms2 = elapsedMs(start);
    std::cout << "Part 2: " << answer2 << "\n";

    std::printf("\nTime: part 1 %.2f ms, part 2 %.2f ms\n", ms1, ms2);
    return 0;
}
