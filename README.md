# Hash-key

[![build](https://github.com/dimzfresh/Hash-key/actions/workflows/ci.yml/badge.svg)](https://github.com/dimzfresh/Hash-key/actions/workflows/ci.yml)

A C++17 command-line tool to calculate and verify SHA-256 checksums for release artifacts. Reads binary files or stdin in 64 KiB chunks. Uses CommonCrypto on macOS and OpenSSL on Linux.

## Build and test

Requires CMake 3.16+, a C++17 compiler, Python 3 for tests and OpenSSL development headers on Linux.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
(cd build && ctest --output-on-failure)
```

## Verify an artifact

```sh
printf abc | build/hashkey -
# ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad

build/hashkey --base64 release.zip
build/hashkey --check "$EXPECTED_SHA256" release.zip
```

Verification returns 0 on a match, 1 on a mismatch and 2 for invalid input or an I/O error. Supply the expected hexadecimal checksum from a trusted release manifest.

The original iOS project shares the C++ sources in `HashKey/Hash`. CMake builds the standalone CLI. The codec accepts padded and unpadded standard Base64 and throws on malformed input.
