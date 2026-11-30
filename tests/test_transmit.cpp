#include <doctest/doctest.h>
#include "codes.hpp"
#include "random.hpp"
#include "transmit.hpp"

static const Code ALL_CODES[] = {Code::None, Code::Hamming, Code::Rep3};

TEST_CASE("p = 0: kazda strategia zwraca kazda probke bez zmian") {
    for (Code ca : ALL_CODES)
        for (Code cb : ALL_CODES) {
            Strategy s{ca, cb};
            Channel ch(0.0, makeRng(1, RngStream::Channel));
            for (int v = 0; v <= 255; v++) {
                auto r = transmitSample(static_cast<uint8_t>(v), s, ch);
                CHECK(int(r.received) == v);
                CHECK(r.flips == 0);
                CHECK(static_cast<int>(r.sent.size()) == cost(s));
            }
        }
}

TEST_CASE("ten sam seed daje te same wyniki transmisji") {
    Strategy s{Code::Hamming, Code::None};
    Channel ch1(0.1, makeRng(7, RngStream::Channel));
    Channel ch2(0.1, makeRng(7, RngStream::Channel));
    for (int v = 0; v <= 255; v++) {
        auto r1 = transmitSample(static_cast<uint8_t>(v), s, ch1);
        auto r2 = transmitSample(static_cast<uint8_t>(v), s, ch2);
        CHECK(r1.received == r2.received);
    }
}