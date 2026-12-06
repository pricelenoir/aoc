#include <string>
#include "util/registry.hpp"
using namespace std;

// ---- Day-specific solutions ----

static int colorToInt(char c) {
    if (c == 'r') return 0;
    else if (c == 'o') return 1;
    else if (c == 'y') return 2;
    else if (c == 'g') return 3;
    else if (c == 'b') return 4;
    else if (c == 'v') return 5;
    return -1;  // Not a color (e.g. the trailing newline) + caller skips it
}

static string solvePart1(const string& input) {
    long long totalDistance {};
    int currentColor {};
    for (const auto& instr : input) {
        int target = colorToInt(instr);
        if (target == -1) break; // Handle trailing newline

        int distance = (target - currentColor + 6) % 6; // Handle wrap around
        if (distance == 0) distance = 6;

        currentColor = target;
        totalDistance += distance;
    }
    return to_string(totalDistance);
}

static string solvePart2(const string& input) {
    long long totalDistance {};
    int counts[6] = {}; // each index stores how many r's, o's, etc.
    for (const auto& instr : input) {
        int color = colorToInt(instr);
        if (color == -1) break; // Handle trailing newline
        counts[color]++;
    }

    // Once we know how many of each color exists,
    // greedily pick the best color each step
    size_t remainingInstr = input.size()-1; // Account for newline
    int currentColor {};
    while (remainingInstr > 0) {
        for (int dist = 6; dist > 0; dist--) {
            int targetColor = (currentColor + dist + 6) % 6;
            if (counts[targetColor] > 0) {
                totalDistance += dist;
                counts[targetColor]--;
                remainingInstr--;
                currentColor = targetColor;
                break;
            }
        } 
    }
    return to_string(totalDistance);
}

// ---- Auto-registration ----

REGISTER_SOLUTION(2026, 2, solvePart1, solvePart2);
