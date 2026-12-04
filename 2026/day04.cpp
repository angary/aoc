#include <fstream>
#include <iostream>
#include <string>
#include <vector>


int min_instructions(const std::string& barcode) {
    for (int n = 1; n <= barcode.size(); n++) {
        std::vector<char> instruction(n);
        bool valid = true;
        for (int i = 0; i < barcode.size(); i++) {
            if (barcode[i] == '?') {
                continue;
            }
            if (instruction[i % n] && instruction[i % n] != barcode[i]) {
                valid = false;
                break;
            } else {
                instruction[i % n] = barcode[i];
            }
        }
        if (valid) {
            return n;
        }
    }
    // Shouldn't be reached
    return 0;
}

int p1(const std::vector<std::string>& barcodes) {
    int res = 0;
    for (const auto& barcode : barcodes) {
        res += min_instructions(barcode);
    }
    return res;
}

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "failed to open file\n";
        return 1;
    }

    std::vector<std::string> barcodes;
    std::string big_barcode;
    std::string line;
    while (std::getline(file, line)) {
        barcodes.push_back(line);
        big_barcode += line;
    }
    
    std::cout << p1(barcodes) << "\n";
    std::cout << min_instructions(big_barcode) << "\n";
    return 0;
}