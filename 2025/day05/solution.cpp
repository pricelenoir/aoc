#include <algorithm>
#include <climits>
#include <string>
#include <utility>
#include <vector>
#include "util/registry.hpp"
#include "util/util.hpp"
using namespace std;

// ---- Day-specific solutions ----

using Range = pair<long long, long long>;

struct Inventory {
    vector<Range> merged;   // sorted, non-overlapping, non-adjacent fresh ranges
    vector<long long> ids;  // available ingredient IDs
};

static Inventory parse(const string& input) {
    vector<string> lines = util::splitLines(input);
    Inventory inv;

    vector<Range> ranges;
    size_t i = 0;
    while (i < lines.size() && lines[i] != "") {
        auto dashPos = lines[i].find("-");
        long long start = stoll(lines[i].substr(0, dashPos));
        long long end = stoll(lines[i].substr(dashPos + 1));
        ranges.push_back({start, end});
        i++;
    }
    i++; // Skip blank line

    // Sort and merge intervals
    sort(ranges.begin(), ranges.end());
    for (const auto& range : ranges) {
        if (inv.merged.empty() || range.first > inv.merged.back().second + 1) {
            // No overlap or adjacency, add new range
            inv.merged.push_back(range);
        } else {
            // Overlaps or adjacent to last range, extend it
            inv.merged.back().second = max(inv.merged.back().second, range.second);
        }
    }

    for (; i < lines.size(); i++) {
        if (!lines[i].empty()) inv.ids.push_back(stoll(lines[i]));
    }
    return inv;
}

static string solvePart1(const string& input) {
    Inventory inv = parse(input);
    int solution = 0;

    for (long long id : inv.ids) {
        // find first range where start > id, then check the one before it
        auto it = upper_bound(inv.merged.begin(), inv.merged.end(), make_pair(id, LLONG_MAX));
        if (it != inv.merged.begin()) {
            --it;
            if (id >= it->first && id <= it->second) {
                solution++;
            }
        }
    }
    return to_string(solution);
}

static string solvePart2(const string& input) {
    Inventory inv = parse(input);
    long long solution = 0;

    // Count total IDs in all merged ranges
    for (const auto& range : inv.merged) {
        solution += (range.second - range.first + 1);
    }
    return to_string(solution);
}

// ---- Auto-registration ----

REGISTER_SOLUTION(2025, 5, solvePart1, solvePart2);
