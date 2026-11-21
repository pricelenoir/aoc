#include "util.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <sys/stat.h>

namespace util {

std::string readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) return "";
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

std::vector<std::string> splitLines(const std::string& s) {
    std::vector<std::string> out;
    std::stringstream ss(s);
    std::string line;
    while (std::getline(ss, line)) out.push_back(line);
    return out;
}

std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> out;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, delim)) out.push_back(item);
    return out;
}

std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace((unsigned char)s[start])) start++;

    size_t end = s.size();
    while (end > start && std::isspace((unsigned char)s[end - 1])) end--;

    return s.substr(start, end - start);
}

std::vector<long long> ints(const std::string& s) {
    std::vector<long long> out;
    size_t i = 0;
    while (i < s.size()) {
        bool isDigit = std::isdigit((unsigned char)s[i]);
        bool isMinus = s[i] == '-' && i + 1 < s.size()
                       && std::isdigit((unsigned char)s[i + 1])
                       && (i == 0 || !std::isdigit((unsigned char)s[i - 1]));
        if (!isDigit && !isMinus) {
            i++;
            continue;
        }

        size_t j = isMinus ? i + 1 : i;
        long long value = 0;
        while (j < s.size() && std::isdigit((unsigned char)s[j])) {
            value = value * 10 + (s[j] - '0');
            j++;
        }
        out.push_back(isMinus ? -value : value);
        i = j;
    }
    return out;
}

} // namespace util
