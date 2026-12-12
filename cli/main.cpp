#include "Hash.hpp"
#include "base64.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <stdexcept>

int main(int argc, char** argv) {
    const std::string usage = "Usage: hashkey [--base64 | --check HEX] FILE  (use - for stdin)\n";
    const std::string option = argc > 1 ? argv[1] : "";
    if (option == "--help" && argc == 2) {
        std::cout << usage;
        return 0;
    }
    const bool check = option == "--check";
    const bool base64 = option == "--base64";
    if ((check && argc != 4) || (base64 && argc != 3) ||
        (!check && !base64 && (argc != 2 || option.find("--") == 0))) {
        std::cerr << usage;
        return 2;
    }
    try {
        std::string expected;
        if (check) {
            expected = argv[2];
            if (expected.size() != 64 || expected.find_first_not_of("abcdefABCDEF0123456789") != std::string::npos) {
                throw std::invalid_argument("Expected 64 hexadecimal digits");
            }
            std::transform(expected.begin(), expected.end(), expected.begin(),
                           [](unsigned char c) { return std::tolower(c); });
        }
        std::ifstream file;
        const std::string path = argv[argc - 1];
        if (path != "-") {
            file.open(path, std::ios::binary);
            if (!file) {
                throw std::runtime_error("Cannot open " + path);
            }
        }
        const auto digest = hashkey::sha256(path == "-" ? std::cin : file);
        const auto actual = hashkey::hex(digest);
        if (check) {
            const bool matches = expected == actual;
            std::cout << (matches ? "OK" : "MISMATCH") << '\n';
            return matches ? 0 : 1;
        }
        std::cout << (base64 ? base64_encode(digest.data(), digest.size()) : actual) << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 2;
    }
}
