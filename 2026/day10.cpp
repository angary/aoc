#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>


using Region = std::vector<std::string>;
using Regions = std::vector<Region>;
using Point = std::pair<int, int>;


const std::vector<int> DI = {0, 1, 0, -1};
const std::vector<int> DJ = {1, 0, -1, 0};

std::vector<Point> find_points_of(const Region& region, char c) {
    std::vector<Point> res;
    for (int i = 0; i < region.size(); i++) {
        for (int j = 0; j < region[i].size(); j++) {
            if (region[i][j] == c) {
                res.push_back({i, j});
            }
        }
    }
    return res;
}




int instruction_count(const Region& region) {
    auto robots = find_points_of(region, '@');
    int instructions = 0;
    for (const auto robot : robots) {
        std::vector<Point> queue = {robot};
        std::set<Point> seen;
        bool found = false;
        while (!found) {
            std::vector<Point> next;
            for (const auto [i, j] : queue) {
                if (seen.contains({i, j})) {
                    continue;
                }
                seen.insert({i, j});
                for (int k = 0; k < 4; k++) {
                    int nI = i + DI[k];
                    int nJ = j + DJ[k];
                    if (nI < 0 || region.size() <= nI || nJ < 0 || region[i].size() <= nJ) {
                        continue;
                    }
                    if (region[nI][nJ] == '.') {
                        next.push_back({nI, nJ});
                    }
                    if (region[nI][nJ] == 'S') {
                        found = true;
                        break;
                    }
                }
            }
            instructions++;
            queue = next;
        }
    }
    return instructions;
}


long p1(const Regions& regions) {
    long res = 1;
    for (const auto region : regions) {
        res *= instruction_count(region);
    }
    return res;
}


int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "failed to open file\n";
        return 1;
    }

    Regions regions;
    Region region;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            regions.push_back(region);
            region.clear();
        } else {
            region.push_back(line);
        }
    }
    regions.push_back(region);

    std::cout << p1(regions) << "\n";
    return 0;
}