#include <fstream>
#include <iostream>
#include <sstream>
#include <string>


const int RED_LIMIT = 12;
const int GREEN_LIMIT = 13;
const int BLUE_LIMIT = 14;

struct Set {
    int red = 0;
    int green = 0;
    int blue = 0;
};

struct Game {
    int id = 0;
    std::vector<Set> sets;
};

Game parse(const std::string& line) {
    std::istringstream in(line);
    Game game;
    std::string label;
    char colon;
    in >> label >> game.id >> colon;

    Set set;
    int count;
    std::string colour;
    while (in >> count >> colour) {
        char sep = colour.back();
        if (sep == ',' || sep == ';') {
            colour.pop_back();
        }
        if (colour == "red") {
            set.red += count;
        } else if (colour == "green") {
            set.green += count;
        } else {
            set.blue += count;
        }

        if (sep != ',') {
            game.sets.push_back(set);
            set = {};
        }
    }
    return game;
}

int p1(const std::vector<Game>& games) {
    int sum = 0;
    for (auto game : games) {
        bool valid = true;
        for (auto set : game.sets) {
            if (set.red > RED_LIMIT || set.green > GREEN_LIMIT || set.blue > BLUE_LIMIT) {
                valid = false;
                break;
            }
        }
        if (valid) {
            sum += game.id;
        }
    }
    return sum;
}

int p2(const std::vector<Game>& games) {
    int res = 0;
    for (auto game : games) {
        int min_red = 0;
        int min_green = 0;
        int min_blue = 0;
        for (auto set : game.sets) {
            min_red = std::max(min_red, set.red);
            min_green = std::max(min_green, set.green);
            min_blue = std::max(min_blue, set.blue);
        }
        res += min_red * min_green * min_blue;
    }
    return res;
}

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "failed to open file\n";
        return 0;
    }

    std::string line;
    std::vector<Game> games;
    while (std::getline(file, line)) {
        games.push_back(parse(line));
    }

    std::cout << p1(games) << "\n";
    std::cout << p2(games) << "\n";
    return 0;
}