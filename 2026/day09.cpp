#include <array>
#include <bit>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>


using Grid = std::vector<std::string>;


// South, East, North, West
constexpr uint S = 1 << 0;
constexpr uint E = 1 << 1;
constexpr uint N = 1 << 2;
constexpr uint W = 1 << 3;
const std::vector<int> DX = {0, 1, 0, -1};
const std::vector<int> DY = {1, 0, -1, 0};


struct Trace {
    char symbol;
    uint dirs;
    int time;
};


constexpr std::array<Trace, 6> TRACES = {{
    {'|', N | S, 2},
    {'-', E | W, 3},
    {'F', S | E, 5},
    {'7', S | W, 7},
    {'L', N | E, 11},
    {'J', N | W, 13},
}};


char trace_for(int adj) {
    for (const auto& t : TRACES) {
        if (t.dirs == adj) return t.symbol;
    }
    return '.';
}


int trace_time(char c) {
    for (const auto& t : TRACES) {
        if (t.symbol == c) return t.time;
    }
    return 0;
}

uint dirs_of(char c) {
    for (const auto& t : TRACES) {
        if (t.symbol == c) return t.dirs;
    }
    return 0;
}

uint64_t print_time(const Grid& grid) {
    uint64_t res = 0;
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            res += trace_time(grid[i][j]) * (1 + i + (j * 1000));
        }
    }
    return res;
}


void print_grid(const Grid& grid) {
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            std::cout << grid[i][j];
        }
        std::cout << "\n";
    }
}


std::pair<uint, uint> get_adj(const Grid& grid, int i, int j) {
    int rows = grid.size();
    int cols = grid[0].size();

    int adj_traces = 0;
    int adj_dots = 0;
    for (int k = 0; k < 4; k++) {
        int nI = i + DY[k];
        int nJ = j + DX[k];
        if (nI < 0 || nI >= rows || nJ < 0 || nJ >= cols) {
            continue;
        }
        char c = grid[nI][nJ];
        if ((k == 0 && (c == '|' || c == 'L' || c == 'J')) || // South
            (k == 1 && (c == '-' || c == '7' || c == 'J')) || // East
            (k == 2 && (c == '|' || c == 'F' || c == '7')) || // North
            (k == 3 && (c == '-' || c == 'F' || c == 'L')) // West
        ) {
            adj_traces |= 1 << k;
        } else if (c == '.') {
            adj_dots |= 1 << k;
        }
    }
    return {adj_traces, adj_dots};
}


Grid repair(Grid grid) {
    int rows = grid.size();
    int cols = grid[0].size();

    while (true) {
        int modified = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                // Only consider damaged traces
                if (grid[i][j] != '.') {
                    continue;
                }
                auto [adj_traces, adj_dots] = get_adj(grid, i, j);
                char c = trace_for(adj_traces);
                if (c == '.') {
                    c = trace_for(adj_traces | adj_dots);
                }
                if (c != '.') {
                    grid[i][j] = c;
                    modified++;
                }
            }
        }
        if (!modified) {
            break;
        }
    }
    return grid;
}


std::set<char> get_possible_traces(uint adj_traces, uint adj_dots) {
    std::set<char> traces;
    if (std::popcount(adj_traces) == 2) {
        traces.insert(trace_for(adj_traces));
    }
    if (std::popcount(adj_traces) == 1) {
        for (int shift = 0; shift < 4; shift++) {
            uint bitmask = adj_traces | (adj_dots & (1 << shift));
            if (std::popcount(bitmask) == 2) {
                traces.insert(trace_for(bitmask));
            }
        }
    }
    if (adj_traces == 0) {
        for (uint m = 0; m < 0b1111; m++) {
            uint mask = adj_dots & m;
            if (std::popcount(mask) == 2) {
                traces.insert(trace_for(mask));
            }
        }
    }
    return traces;
}


int get_obstacles_count(const Grid& grid) {
    int obstacles = 0;
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            if (grid[i][j] == '#') {
                obstacles++;
            }
        }
    }
    return obstacles;
}

constexpr uint opposite(uint dir) {
    return ((dir << 2) | (dir >> 2)) & 0xFu;
}


int cycle_size(const Grid& grid, int x, int y) {
    // Opposite of lower index direction
    uint start_dirs = dirs_of(grid[y][x]);
    uint prev_dir = start_dirs & -start_dirs;
    std::pair<int, int> curr = {y, x};

    std::set<std::pair<int, int>> seen;

    while (!seen.contains(curr)) {
        seen.insert(curr);
        // Calculate next spot
        uint dirs = dirs_of(grid[curr.first][curr.second]);
        uint next_dir = dirs & ~prev_dir;
        int i = std::countr_zero(next_dir);
        
        // Update to become next spot
        curr = {curr.first + DY[i], curr.second + DX[i]};
        prev_dir = opposite(next_dir);

        // If next spot is empty we aren't a cycle
        if (grid[curr.first][curr.second] == '.' ) {
            return 0;
        }
    }
    return seen.size();
}


Grid hamiltonian_cycle(Grid& grid) {
    int n = (grid.size() * grid[0].size()) - get_obstacles_count(grid);
    int rows = grid.size();
    int cols = grid[0].size();

    // Fill in neighbours of placed cells that only have one possible trace
    auto propagate = [&](std::vector<std::pair<int, int>>& placed) -> bool {
        for (int p = 0; p < placed.size(); p++) {
            auto [i, j] = placed[p];
            for (int k = 0; k < 4; k++) {
                int nI = i + DY[k];
                int nJ = j + DX[k];
                if (nI < 0 || nI >= rows || nJ < 0 || nJ >= cols || grid[nI][nJ] != '.') {
                    continue;
                }
                auto [adj_traces, adj_dots] = get_adj(grid, nI, nJ);
                auto traces = get_possible_traces(adj_traces, adj_dots);
                if (traces.size() != 1) {
                    continue;
                }
                grid[nI][nJ] = *traces.begin();
                placed.push_back({nI, nJ});
                int m = cycle_size(grid, nJ, nI);
                if (m != 0 && m != n) {
                    return false;
                }
            }
        }
        return true;
    };

    // Backtrack on possible traces
    auto extend = [&](this auto&& self) -> bool {
        bool complete_cycle = true;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] != '.') {
                    continue;
                }
                complete_cycle = false;
                // Infer the posibilities of what could fit in the location
                auto [adj_traces, adj_dots] = get_adj(grid, i, j);
                // Impossible to connect to > 2 traces
                for (char c : get_possible_traces(adj_traces, adj_dots)) {
                    grid[i][j] = c;
                    std::vector<std::pair<int, int>> placed = {{i, j}};
                    // Do not recurse if we have a cycle of size m < n
                    int m = cycle_size(grid, j, i);
                    if (m == n || (m == 0 && propagate(placed) && self())) {
                        return true;
                    }
                    for (auto [pI, pJ] : placed) {
                        grid[pI][pJ] = '.';
                    }
                }
                // Nothing worked
                return false;
            }
        }
        return complete_cycle;
    };

    std::vector<std::pair<int, int>> all;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            all.push_back({i, j});
        }
    }
    propagate(all);
    extend();
    return grid;
}


int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "failed to open file\n";
        return 1;
    }

    std::string line;
    std::vector<std::string> grid;
    while (std::getline(file, line)) {
        grid.push_back(line);
    }

    Grid repaired = repair(grid);
    print_grid(repaired);
    std::cout << print_time(repaired) << "\n";
    Grid complete = hamiltonian_cycle(grid);
    print_grid(complete);
    std::cout << print_time(complete) << "\n";
    return 0;
}