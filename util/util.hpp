#pragma once
#include <string>
#include <vector>

namespace util {
    std::string readFile(const std::string& path);
    std::vector<std::string> splitLines(const std::string& s);
    std::vector<std::string> split(const std::string& s, char delim);
    std::string trim(const std::string& s);

    // All integers appearing in s, in order. A '-' counts as a minus sign only
    // when it isn't directly after a digit, so "3-5" gives {3, 5} and "x=-2" gives {-2}.
    std::vector<long long> ints(const std::string& s);
}
