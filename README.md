# Hash-key

Stream a file or stdin through SHA-256. Print hex or Base64, or verify a trusted hex digest. Uses CommonCrypto on macOS and OpenSSL on Linux.

## Build

C++17 · CMake 3.16+ · Python 3 for tests · OpenSSL development headers on Linux

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
(cd build && ctest --output-on-failure)
```

## Run

```sh
printf abc | build/hashkey -
build/hashkey --base64 release.zip
build/hashkey --check "$EXPECTED_SHA256" release.zip
```

Set `EXPECTED_SHA256` to 64 hex digits from a trusted manifest. Verification exits with `0` for a match, `1` for a mismatch and `2` for invalid input or an I/O error.

[CLI](cli/main.cpp) · [Shared C++ library](HashKey/Hash/) · [Tests](tests/) · [CI](.github/workflows/ci.yml)
