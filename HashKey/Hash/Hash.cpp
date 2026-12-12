#include "Hash.hpp"
#include <stdexcept>

#if defined(__APPLE__) && !defined(HASHKEY_OPENSSL)
#include <CommonCrypto/CommonDigest.h>
#else
#include <memory>
#include <openssl/evp.h>
#endif

namespace hashkey {
namespace {
void require_success(int result) {
    if (result != 1) {
        throw std::runtime_error("SHA-256 provider failed");
    }
}
}

Digest sha256(std::istream& input) {
    Digest digest{};
    std::array<char, 64 * 1024> buffer;
#if defined(__APPLE__) && !defined(HASHKEY_OPENSSL)
    CC_SHA256_CTX context;
    require_success(CC_SHA256_Init(&context));
#else
    std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> context(EVP_MD_CTX_new(), EVP_MD_CTX_free);
    if (!context) {
        throw std::runtime_error("Cannot allocate SHA-256 context");
    }
    require_success(EVP_DigestInit_ex(context.get(), EVP_sha256(), nullptr));
#endif
    while (input.read(buffer.data(), buffer.size()) || input.gcount() > 0) {
#if defined(__APPLE__) && !defined(HASHKEY_OPENSSL)
        require_success(CC_SHA256_Update(&context, buffer.data(), static_cast<CC_LONG>(input.gcount())));
#else
        require_success(EVP_DigestUpdate(context.get(), buffer.data(), static_cast<std::size_t>(input.gcount())));
#endif
    }
    if (input.bad() || !input.eof()) {
        throw std::runtime_error("Input read failed");
    }
#if defined(__APPLE__) && !defined(HASHKEY_OPENSSL)
    require_success(CC_SHA256_Final(digest.data(), &context));
#else
    require_success(EVP_DigestFinal_ex(context.get(), digest.data(), nullptr));
#endif
    return digest;
}

std::string hex(const Digest& digest) {
    constexpr char alphabet[] = "0123456789abcdef";
    std::string output;
    output.reserve(2 * digest.size());
    for (auto byte : digest) {
        output += alphabet[byte >> 4];
        output += alphabet[byte & 15];
    }
    return output;
}
}
