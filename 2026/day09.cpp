#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using Grid = std::vector<std::string>;


// South, East, North, West
constexpr int S = 1 << 0;
constexpr int E = 1 << 1;
constexpr int N = 1 << 2;
constexpr int W = 1 << 3;
const std::vector<int> DX = {0, 1, 0, -1};
const std::vector<int> DY = {1, 0, -1, 0};

struct Trace {
    char symbol;
    int dirs;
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


char trace_for(int dirs) {
    for (const auto& t : TRACES) {
        if (t.dirs == dirs) return t.symbol;
    }
    return '.';
}

int trace_time(char c) {
    for (const auto& t : TRACES) {
        if (t.symbol == c) return t.time;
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


uint64_t p1(Grid grid) {
    int rows = grid.size();
    int cols = grid[0].size();

    auto in_bounds = [&](int i, int j) -> bool {
        return 0 <= i && i < rows && 0 <= j && j < cols;
    };

    // For each square calculate if we can fill it in by determining degree
    while (true) {
        int modified_count = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                // Only consider damaged traces
                if (grid[i][j] != '.') {
                    continue;
                }
                // Consider how many vacant adjacents
                int adj_traces = 0;
                int adj_dots = 0;
                int vacant_count = 0;
                for (int k = 0; k < 4; k++) {
                    int nI = i + DY[k];
                    int nJ = j + DX[k];
                    if (!in_bounds(nI, nJ)) {
                        continue;
                    }
                    char c = grid[nI][nJ];
                    if (c == '.') {
                        adj_dots |= 1 << k;
                    } else if ((k == 0 && (c == '|' || c == 'L' || c == 'J')) || // South
                        (k == 1 && (c == '-' || c == '7' || c == 'J')) || // East
                        (k == 2 && (c == '|' || c == 'F' || c == '7')) || // North
                        (k == 3 && (c == '-' || c == 'F' || c == 'L')) // West
                    ) {
                        adj_traces |= 1 << k;
                    }
                }
                // Determine if we've modified
                char c = trace_for(adj_traces);
                if (c == '.') {
                    c = trace_for(adj_traces | adj_dots);
                }
                if (c != '.') {
                    grid[i][j] = c;
                    modified_count++;
                }
            }
        }
        if (!modified_count) {
            break;
        }
    }
    return print_time(grid);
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

    std::cout << p1(grid) << "\n";
}