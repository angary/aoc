
#include <fstream>
#include <iostream>

using Grid = std::vector<std::vector<char>>;

int p1(Grid& grid, int height, int width) {
    int res = 0;
    for (int i = 0; i < height - 1; i++) {
        for (int j = 0; j < width - 1; j++) {
            if (grid[i][j] == '.') {
                continue;
            }
            int max_k = std::min(width - j, height - i);
            for (int k = 1; k < max_k; k++) {
                if (grid[i][j+k] == '#' && grid[i+k][j] == '#' && grid[i+k][j+k] == '#') {
                    res++;
                }
                
            }
        }
    }
    return res;
}

int p2(Grid& grid, int height, int width) {
    int res = 0;
    for (int i = 0; i < height - 1; i++) {
        for (int j = 0; j < width - 1; j++) {
            if (grid[i][j] == '.') {
                continue;
            }
            for (int a = 0; a <= j; a++) {
                int max_b = std::min(width - j, height - i - a);
                for (int b = 1; b < max_b; b++) {
                    char ne = grid[i+a][j+b];
                    char se = grid[i+a+b][j+b-a];
                    char sw = grid[i+b][j-a];
                    if (ne == '#' && se == '#' && sw == '#') {
                      res++;
                    }
                }
            }
        }
    }
    return res;
}

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "failed to open file\n";
        return 1;
    }

    // Construct grid
    std::vector<std::vector<char>> grid;
    std::string line;
    while (std::getline(file, line)) {
        grid.emplace_back(line.begin(), line.end());
    }

    int height = grid.size();
    int width = grid[0].size();
    std::cout << height << " " << width << "\n";

    std::cout << p1(grid, height, width) << "\n";
    std::cout << p2(grid, height, width) << "\n";

    return 0;
}
