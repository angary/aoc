#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <regex>
#include <string>
#include <unordered_set>
#include <vector>


int f(const std::vector<std::string>& buttons) {
    int res = 0;
    std::unordered_set<int> outputs;

    // For p1 use max recusion depth of 3 & remove 10000 limit
    auto dfs = [&](auto& self, int x) -> void {
        for (int i = 0; i < buttons.size(); i++) {
            std::string button = buttons[i];

            int nx;
            if (button == "bksp") {
                nx = x / 10;
            } else if (button == "oct") {
                nx = std::stoi(std::format("{:o}", x));
            } else if (button.contains("->")) {
                std::string t = std::to_string(x);
                std::replace(t.begin(), t.end(), button[0], button.back());
                nx = std::stoi(t);
            } else if (button[0] == '/') {
                nx = x / std::stoi(button.substr(1));
            } else if (button[0] == '*') {
                nx = x * std::stoi(button.substr(1));
            } else {
                nx = (x * 10) + std::stoi(button);
            }

            if (nx < 10000 && !outputs.contains(nx)) {
                outputs.insert(nx);
                self(self, nx);
            }
        }
    };

    dfs(dfs, 0);
    return std::accumulate(outputs.begin(), outputs.end(), 0);
}


int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "failed to open file\n";
        return 1;
    }

    std::string line;
    std::getline(file, line);
    // Match everything in square brackets as not as not ']'
    std::regex pattern(R"(\[([^\]]*)\])");
    auto begin = std::sregex_iterator(line.begin(), line.end(), pattern);
    auto end = std::sregex_iterator();
    std::vector<std::string> buttons;
    for (auto it = begin; it != end; it++) {
        auto match = *it;
        buttons.push_back(match[1]);
    }

    std::cout << f(buttons) << "\n";
    return 0;
}
