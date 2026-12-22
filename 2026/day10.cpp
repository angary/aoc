#include <fstream>
#include <iostream>
#include <map>
#include <queue>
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
    for (const auto& region : regions) {
        res *= instruction_count(region);
    }
    return res;
}


// Distance from every cell to `target`, -1 if it can't be reached
std::vector<std::vector<int>> distances_to(const Region& region, Point target) {
    std::vector<std::vector<int>> dist(region.size(), std::vector<int>(region[0].size(), -1));
    std::vector<Point> queue = {target};
    int steps = 0;
    while (!queue.empty()) {
        std::vector<Point> next;
        for (const auto [i, j] : queue) {
            if (region[i][j] == '#' || dist[i][j] != -1) {
                continue;
            }
            dist[i][j] = steps;
            for (int k = 0; k < 4; k++) {
                next.push_back({i + DI[k], j + DJ[k]});
            }
        }
        steps++;
        queue = next;
    }
    return dist;
}


// Lower bound on the instructions left: the furthest robot from its shelter
int estimate(const std::vector<Point>& robots, const std::vector<std::vector<std::vector<int>>>& dists) {
    int furthest = 0;
    for (int r = 0; r < robots.size(); r++) {
        auto [i, j] = robots[r];
        if (i != -1) {
            furthest = std::max(furthest, dists[r][i][j]);
        }
    }
    return furthest;
}


// Apply one instruction to every robot. A robot that walks into a wall stays
// put, and a robot that reaches its shelter stays there as {-1, -1}.
std::vector<Point> move(const Region& region, std::vector<Point> robots, int k) {
    for (auto& [i, j] : robots) {
        if (i == -1) {
            continue;
        }
        int nI = i + DI[k];
        int nJ = j + DJ[k];
        if (region[nI][nJ] == 'S') {
            i = -1;
            j = -1;
        } else if (region[nI][nJ] != '#') {
            i = nI;
            j = nJ;
        }
    }
    return robots;
}


int broadcast_count(const Region& region) {
    auto robots = find_points_of(region, '@');
    auto shelters = find_points_of(region, 'S');

    std::vector<std::vector<std::vector<int>>> dists;
    for (const auto shelter : shelters) {
        dists.push_back(distances_to(region, shelter));
    }

    // A* - choose state with the lowest instructions + estimate
    std::map<std::vector<Point>, int> instructions;
    std::priority_queue<std::pair<int, std::vector<Point>>> queue;
    instructions[robots] = 0;
    queue.push({-estimate(robots, dists), robots});

    while (!queue.empty()) {
        auto current = queue.top().second;
        queue.pop();
        int count = instructions[current];
        if (estimate(current, dists) == 0) {
            return count;
        }
        for (int k = 0; k < 4; k++) {
            auto next = move(region, current, k);
            if (instructions.contains(next) && instructions[next] <= count + 1) {
                continue;
            }
            instructions[next] = count + 1;
            queue.push({-(count + 1 + estimate(next, dists)), next});
        }
    }
    return -1;
}


long p2(const Regions& regions) {
    long res = 1;
    for (const auto& region : regions) {
        res *= broadcast_count(region);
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
    std::cout << p2(regions) << "\n";
    return 0;
}