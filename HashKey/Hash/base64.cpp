#include "base64.hpp"
#include <array>
#include <stdexcept>

namespace {
constexpr char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

const auto lookup = [] {
    std::array<int, 256> table{};
    table.fill(-1);
    for (int index = 0; index < 64; ++index) {
        table[static_cast<unsigned char>(alphabet[index])] = index;
    }
    return table;
}();
}

std::string base64_encode(const BYTE* data, unsigned int size) {
    std::string result;
    result.reserve((static_cast<std::size_t>(size) + 2) / 3 * 4);
    for (std::size_t i = 0; i < size; i += 3) {
        const unsigned a = data[i];
        const unsigned b = i + 1 < size ? data[i + 1] : 0;
        const unsigned c = i + 2 < size ? data[i + 2] : 0;
        result += alphabet[a >> 2];
        result += alphabet[((a & 3) << 4) | (b >> 4)];
        result += i + 1 < size ? alphabet[((b & 15) << 2) | (c >> 6)] : '=';
        result += i + 2 < size ? alphabet[c & 63] : '=';
    }
    return result;
}

std::vector<BYTE> base64_decode(const std::string& input) {
    const auto end = input.find('=');
    const auto count = end == std::string::npos ? input.size() : end;
    if (count % 4 == 1 || input.size() - count > 2 ||
        (end != std::string::npos && (input.size() % 4 || input.find_first_not_of('=', end) != std::string::npos))) {
        throw std::invalid_argument("Invalid Base64 padding");
    }
    std::vector<BYTE> bytes;
    unsigned bits = 0;
    unsigned available = 0;
    for (std::size_t i = 0; i < count; ++i) {
        const int value = lookup[static_cast<unsigned char>(input[i])];
        if (value < 0) {
            throw std::invalid_argument("Invalid Base64 character");
        }
        bits = (bits << 6) | static_cast<unsigned>(value);
        available += 6;
        if (available >= 8) {
            available -= 8;
            bytes.push_back(static_cast<BYTE>(bits >> available));
        }
    }
    if ((bits & ((1u << available) - 1)) != 0) {
        throw std::invalid_argument("Nonzero Base64 padding bits");
    }
    return bytes;
}
