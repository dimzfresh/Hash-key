#include "base64.hpp"
#include <stdexcept>

int main() {
    std::vector<BYTE> bytes;
    for (int i = 0; i < 256; ++i) {
        bytes.push_back(static_cast<BYTE>(i));
        auto encoded = base64_encode(bytes.data(), bytes.size());
        if (base64_decode(encoded) != bytes) return 1;
        while (encoded.back() == '=') encoded.pop_back();
        if (base64_decode(encoded) != bytes) return 1;
    }
    for (auto bad : {"A", "A===", "abc!", "Zg=x", "Zh==", "Zm9=", "==="}) {
        try {
            base64_decode(bad);
            return 1;
        } catch (const std::invalid_argument&) {
            continue;
        }
    }
    return 0;
}
