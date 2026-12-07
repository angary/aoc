#include <cmath>
#include <deque>
#include <fstream>
#include <iostream>
#include <queue>
#include <ranges>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>


struct Point {
    int x;
    int y;
    Point operator+(const Point o) const {
        return {x + o.x, y + o.y};
    }
    Point operator-(const Point o) const {
        return {x - o.x, y - o.y};
    }
    bool operator==(const Point&) const = default;
};


using Graph = std::unordered_map<int, std::vector<int>>;
using Grid = std::vector<std::vector<int>>;


std::vector<int> get_corners(const Graph& graph) {
    std::vector<int> res;
    for (const auto& [u, adj] : graph) {
        if (adj.size() == 2) {
            res.push_back(u);
        }
    }
    return res;
}


Grid build_grid(const Graph& graph) {
    int width = sqrt(graph.size());
    std::vector<std::vector<int>> grid(width, std::vector<int>(width, -1));

    // Arbitrary corner & build "top" row
    grid[0][0] = get_corners(graph)[0];
    grid[0][1] = graph.at(grid[0][0])[0];
    std::unordered_set<int> seen = {grid[0][0], grid[0][1]};
    for (int i = 2; i < width - 1; i++) {
        for (auto adj : graph.at(grid[0][i-1])) {
            if (graph.at(adj).size() == 3 && !seen.contains(adj)) {
                seen.insert(adj);
                grid[0][i] = adj;
                break;
            }
        }
    }
    for (auto adj : graph.at(grid[0][width-2])) {
        if (graph.at(adj).size() == 2) {
            grid[0][width-1] = adj;
            seen.insert(adj);
        }
    }

    // Build remaining rows
    for (int i = 1; i < width; i++) {
        for (int j = 0; j < width; j++) {
            for (auto adj : graph.at(grid[i-1][j])) {
                if (!seen.contains(adj)) {
                    seen.insert(adj);
                    grid[i][j] = adj;
                    break;
                }
            }
        }
    }
    return grid;
}


Point get_point(const Grid& grid, int target) {
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            if (grid[i][j] == target) {
                return {i, j};
            }
        }
    }
    return {0, 0};
}


int p1(const Graph& graph) {
    int l = std::sqrt(graph.size());
    int curr = 0;
    
    auto corners = get_corners(graph);
    std::queue<int> q(std::deque<int>(corners.begin(), corners.end()));
    std::unordered_set<int> seen(corners.begin(), corners.end());

    while (q.size() != 1) {
        auto u = q.front();
        q.pop();
        for (const auto v : graph.at(u)) {
            if (!seen.contains(v)) {
                seen.insert(v);
                q.push(v);
            }
        }
    }
    return q.front();
}


Point p2(const Graph& graph, int target) {
    Grid grid = build_grid(graph);

    // Get coords
    Point p1 = get_point(grid, 1);
    Point p2 = get_point(grid, 2);
    Point p3 = get_point(grid, 3);
    Point curr = get_point(grid, target);
    Point t1 = {47, 30};
    Point t2 = {29, 59};
    Point t3 = {56, 35};

    // Try al 8 orientations of the grid
    for (bool reverse : {false, true}) {
        for (int dx : {1, -1}) {
            for (int dy : {1, -1}) {
                auto orient = [&](Point d) {
                    if (reverse){
                        std::swap(d.x, d.y);
                    } 
                    return Point{d.x * dx, d.y * dy};
                };
                if (t1 + orient(p2 - p1) == t2 && t1 + orient(p3 - p1) == t3) {
                    return t1 + orient(curr - p1);
                }
            }
        }
    }
    return {-1, -1};
}


int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "failed to open file\n";
        return 1;
    }

    Graph graph;
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;

        std::getline(ss, token, '-');
        int u = std::stoi(token);

        while (std::getline(ss, token, ',')) {
            int v = std::stoi(token);
            graph[u].push_back(v);
            graph[v].push_back(u);
        }
    }

    std::cout << p1(graph) << "\n";
    auto [x, y] = p2(graph, 2026);
    std::cout << x << " " << y << "\n";
    return 0;
}
