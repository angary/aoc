#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>


struct Point {
    int x;
    int y;
    Point operator+(const Point o) const {
        return {x + o.x, y + o.y};
    }
};

using Instructions = std::unordered_map<std::string, std::string>;


Point parse_point(const std::string& s) {
    Point p;
    char comma;
    std::istringstream(s) >> p.x >> comma >> p.y;
    return p;
}


Point p1(const Instructions& instructions) {
    std::unordered_map<std::string, Point> memo;

    auto locate = [&](this auto&& self, const std::string& name) -> Point {
        if (memo.contains(name)) {
            return memo[name];
        }

        std::istringstream ss(instructions.at(name));
        std::string skip, kind;
        ss >> skip >> skip >> kind;

        Point p;
        if (kind == "at") {
            std::string coords;
            ss >> coords;
            p = parse_point(coords);
        } else if (kind == "between") {
            std::string a, b;
            ss >> a >> skip >> b;
            Point pa = self(a);
            Point pb = self(b);
            p = {(pa.x + pb.x) / 2, (pa.y + pb.y) / 2};
        } else {
            std::string base;
            ss >> skip >> base;
            p = self(base) + parse_point(kind);
        }
        return memo[name] = p;
    };

    return locate("SHOVEL");
}


int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "failed to open file\n";
        return 1;
    }

    Instructions instructions;
    std::string line;
    while (std::getline(file, line)) {
        // Grab the first word
        std::string key = line.substr(0, line.find(' '));
        instructions[key] = line;
    }

    Point p = p1(instructions);
    std::cout << p.x << "," << p.y << "\n";
    return 0;
}
