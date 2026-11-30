#include "transmit.hpp"

#include "frame.hpp"
#include "sample.hpp"

TransmitResult transmitSample(uint8_t v, Strategy s, Channel& ch) {
    TransmitResult r;
    r.original = v;

    // nadawanie
    auto [a,b] = split(v);
    r.sent = buildFrame(encode(s.a,a),encode(s.b,b));

    // kanal
    r.arrived = r.sent;
    r.flips = ch.corrupt(r.arrived);

    // odbieranie
    auto [wa,wb] = splitFrame(r.arrived,s);
    r.received = join(decode(s.a,wa),decode(s.b,wb));

    return r;
}
