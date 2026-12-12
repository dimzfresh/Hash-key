#pragma once

#include <string>
#include <vector>

using BYTE = unsigned char;
std::string base64_encode(const BYTE* data, unsigned int size);
std::vector<BYTE> base64_decode(const std::string& input);
