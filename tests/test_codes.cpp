#include <doctest/doctest.h>
#include "codes.hpp"

TEST_CASE("length i cost") {
    CHECK(length(Code::None) == 4);
    CHECK(length(Code::Hamming) == 7);
    CHECK(length(Code::Rep3) == 12);
    CHECK(cost({Code::Hamming, Code::None}) == 11);
    CHECK(cost({Code::Rep3, Code::Rep3}) == 24);
}

TEST_CASE("decode(encode(x)) == x dla kazdego kodu i x = 0..15") {
    for (Code c : {Code::None, Code::Hamming, Code::Rep3})
        for (int x = 0; x < 16; x++) {
            auto w = encode(c, static_cast<uint8_t>(x));
            CHECK(static_cast<int>(w.size()) == length(c));
            CHECK(int(decode(c, w)) == x);
        }
}