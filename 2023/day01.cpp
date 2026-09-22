#include <iostream>
#include <fstream>
#include<map>


auto is_digit = [](unsigned char c) { return std::isdigit(c); };

std::map<std::string, int> digits = {
    {"zero", 0},
    {"one", 1},
    {"two", 2},
    {"three", 3},
    {"four", 4},
    {"five", 5},
    {"six", 6},
    {"seven", 7},
    {"eight", 8},
    {"nine", 9},
};

int calibration_value_2(std::string& line) {
    int l = digits[line.find_first_of(digits)];
    int r = digits[line.find_last_of(digits)];
    return (l * 10) + r;
}


int calibration_value_1(std::string& line) {
    return (line[line.find_first_of(is_digit)] - '0') * 10 + (line[line.find_last_of(is_digit)] - '0');
}

int main() {
    std::ifstream file{"input.txt"};

    int result = 0;
    for (std::string line; std::getline(file, line);) {
        result += calibration_value_2(line);
    }

    std::cout << result << '\n';
}
