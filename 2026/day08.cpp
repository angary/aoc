#include <algorithm>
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


std::string p2(const std::string& seed, uint64_t start, int length) {
    start += 100'000'000'000'000;
    return "";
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

    std::cout << p1(seed, start, length);
    return 0;
}
// abcde
// abcdea
// abcdeacb