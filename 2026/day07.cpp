#include <cstddef>
#include <deque>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>


struct Point {
    double x;
    double y;
    Point operator+(const Point o) const {
        return {x + o.x, y + o.y};
    }
    Point operator-(const Point o) const {
        return {x - o.x, y - o.y};
    }
    Point operator*(double k) const {
        return {x * k, y * k};
    }
    Point operator/(double k) const {
        return {x / k, y / k};
    }
};

using Term = std::pair<std::string, double>;
struct Equation {
    std::vector<Term> terms;
    Point rhs{0, 0};

    void add(const std::string& name, double coef) {
        for (auto& [n, c] : terms) {
            if (n == name) {
                c += coef;
                return;
            }
        }
        terms.emplace_back(name, coef);
    }
};

using Instructions = std::unordered_map<std::string, std::string>;


Point parse_point(const std::string& s) {
    Point p;
    char comma;
    std::istringstream(s) >> p.x >> comma >> p.y;
    return p;
}

// DFS approach suitable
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
            p = (self(a) + self(b)) / 2;
        } else { // <name> is (dx, dy) from <kind>
            std::string base;
            ss >> skip >> base;
            p = self(base) + parse_point(kind);
        }
        return memo[name] = p;
    };

    return locate("SHOVEL");
}

// Propagation attempt (doens't work)
Point p2(const Instructions& instructions) {
    // Contains unsolved eqns
    std::vector<Equation> equations;

    for (const auto& [_, line] : instructions) {
        std::istringstream ss(line);
        std::string name, skip, kind;
        ss >> name >> skip >> kind;

        Equation eqn;
        if (kind == "at") {
            std::string coords;
            ss >> coords;
            eqn.add(name, 1);
            eqn.rhs = parse_point(coords);
        } else if (kind == "between") {
            std::string a, b;
            ss >> a  >> skip >> b;
            eqn.add(name, 2);
            eqn.add(a, -1);
            eqn.add(b, - 1);
        } else { // 
            std::string base;
            ss >> skip >> base;
            eqn.add(name, 1);
            eqn.add(base, -1);
            eqn.rhs = parse_point(kind);
        }
        equations.push_back(std::move(eqn));
    }

    // Mapping from variable -> vector<index of equations including it>
    std::unordered_map<std::string, std::vector<size_t>> by_var;
    for (size_t i = 0; i < equations.size(); i++) {
        for (const auto& t : equations[i].terms) {
            by_var[t.first].push_back(i);
        }
    }

    // Contains solved values
    std::unordered_map<std::string, Point> memo;
    std::deque<size_t> queue;
    for (size_t i = 0; i < equations.size(); i++) {
        queue.push_back(i);
    }

    auto solve = [&](const Equation& eqn) -> std::optional<std::pair<std::string, Point>> {
        Point rhs = eqn.rhs;
        const Term* unknown = nullptr;
        for (const auto& t : eqn.terms) {
            const auto [name, coef] = t;
            if (coef == 0) {
                continue;
            }
            auto it = memo.find(name);
            if (it != memo.end()) {
                rhs = rhs - it->second * coef; // Update RHS if known
            } else if (unknown) {
                return std::nullopt; // still has unknown vars / unsolvable
            } else {
                unknown = &t; // update unknown var
            }
        }
        if (!unknown) {
            return std::nullopt; // no unknowns
        }
        return std::pair{unknown->first, rhs / unknown->second};
    };

    while (!queue.empty()) {
        size_t i = queue.front();
        queue.pop_front();
        if (auto res = solve(equations[i])) {
            memo[res->first] = res->second;
            queue.append_range(by_var[res->first]);
        }
    }

    return memo["X"];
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

    Point p;
    p = p1(instructions);
    std::cout << p.x << "," << p.y << "\n";

    p = p2(instructions);
    std::cout << p.x << "," << p.y << "\n";
    return 0;
}
