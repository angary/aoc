#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>

std::string p1(const std::string& seed, int start, int length) {
    int n = start + length;
    std::string s = seed;
    for (int i = 1; i < n - seed.size(); i++) {
        std::string add = s.substr(i - 1, i);
        std::reverse(add.begin(), add.end());
        s += add;
    }
    return s.substr(start - 1, length);
}


std::string p2(const std::string& seed, uint64_t start, uint64_t length) {
    uint64_t k = seed.size();

    // Quadratic formula to derive level of triangular number
    auto level_of = [](uint64_t x) -> uint64_t {
        return (-1 + std::sqrt(1 + (8 * x))) / 2;
    };

    // Area of triangle above level for triangular numbers
    auto area_above_level = [](uint64_t level) -> uint64_t {
        return (level * (level + 1)) / 2;
    };

    // Recursive function to find char at index
    auto char_at = [&](this auto&& self, uint64_t i) -> char {
        if (i < k) {
            return seed[i];
        }
        uint64_t x = i - k; // triangular number
        uint64_t level = level_of(x);
        uint64_t offset = x - area_above_level(level);
        return self(level + level - offset);
    };

    std::string res = "";
    for (int i = 0; i < length; i++) {
        res += char_at(start - 1 + i);
    }
    return res;
}


int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "failed to open file\n";
        return 1;
    }

    std::string tmp, seed;
    uint64_t start, length;
    file >> tmp >> seed;
    file >> tmp >> tmp >> start;
    file >> tmp >> tmp >> length;

    std::cout << p1(seed, start, length) << "\n";
    std::cout << p2(seed, start + 100'000'000'000'000, length) << "\n";
    return 0;
}