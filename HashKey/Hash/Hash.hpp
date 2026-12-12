#pragma once

#include <array>
#include <istream>
#include <string>

namespace hashkey {
using Digest = std::array<unsigned char, 32>;

Digest sha256(std::istream& input);
std::string hex(const Digest& digest);
}
