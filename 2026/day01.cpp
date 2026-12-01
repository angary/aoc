#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

constexpr int N = 3;

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "failed to open file\n";
        return 1;
    }

    std::unordered_map<int,int> freq_map;
    int num;
    while (file >> num) {
        freq_map[num]++;
    }

    std::vector<std::pair<int, int>> freq(freq_map.begin(), freq_map.end());
    std::sort(freq.begin(), freq.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    long p1_res = 1;
    long p2_res = 1;
    for (int i = 0; i < N; i++) {
        p1_res *= freq[i].first;
        p2_res *= freq.rbegin()[i].first;
    }


    std::cout << "part 1: " << p1_res << "\n";
    std::cout << "part 2: " << p2_res << "\n";
    return 0;
}