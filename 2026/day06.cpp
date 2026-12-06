#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using Graph = std::unordered_map<int, std::vector<int>>;


std::vector<int> get_corners(Graph graph) {
    std::vector<int> res;
    for (const auto& [u, adj] : graph) {
        if (adj.size() == 2) {
            res.push_back(u);
        }
    }
    return res;
}


int p1(Graph graph) {
    int l = std::sqrt(graph.size());
    int curr = 0;

    std::vector<std::unordered_set<int>> ds;
    for (const auto corner : get_corners(graph)) {
        std::vector<int> q;
        q.push_back(corner);
        std::unordered_set<int> seen;
        seen.insert(corner);

        for (int i = 1; i < l; i++) {
            std::vector<int> next;
            for (const auto u : q) {
                for (const auto v : graph[u]) {
                    std::cout << " " << v << "\n";
                    if (!seen.contains(v)) {
                        seen.insert(v);
                        next.push_back(v);
                    }
                }
            }
            q = next;
        }
        ds.emplace_back(q.begin(), q.end());
    }
    for (const auto u : ds[0]) {
        if (ds[1].contains(u) && ds[2].contains(u) && ds[3].contains(u)) {
            return u;
        }
    }
    return 0;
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
    return 0;
}