#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

const int N = 6;

const std::vector<std::pair<char, int>> waypoints = {
    {'r', 0},
    {'v', 5},
    {'b', 4},
    {'g', 3},
    {'y', 2},
    {'o', 1},
};

const std::unordered_map<char, int> position(waypoints.begin(), waypoints.end());

int steps(int src, int dest) {
    return (dest - src + N - 1) % N + 1;
}

int p1(const std::string& s) {
    int res = 0;
    for (char c : s) {
        int dest = position.at(c);
        res += steps(res % N, dest);
    }
    return res;
}

int p2(const std::string& s) {
    std::unordered_map<char, int> freq;
    for (char c : s) {
        freq[c]++;
    }
    int res = 0;
    for (const auto& [c, i] : waypoints) {
        if (freq[c] == 0) {
            continue;
        }
        res += steps(res % N, i) + N * (freq[c] - 1);
    }
    return res;
}

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "failed to open file\n";
        return 1;
    }

    std::string s;
    file >> s;

    std::cout << p1(s) << "\n";
    std::cout << p2(s) << "\n";
    return 0;
}