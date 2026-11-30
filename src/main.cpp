#include <iomanip>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <cstdint>

#include "bits.hpp"
#include "channel.hpp"
#include "codes.hpp"
#include "random.hpp"
#include "sample.hpp"
#include "signal_io.hpp"
#include "transmit.hpp"
#include "types.hpp"

constexpr bool demo_gen_transmit = true;    // demo czesci z generowaniem i transmisja probek

static void printBits(const std::vector<bool>& bits) {
    for (auto b : bits) std::cout << (b ? '1' : '0');
}

static void demoGenTransmit() {
    const uint32_t seed = 232333;
    const double p = 0.05;

    std::vector<uint8_t> samples = generateSaw(15, 6);

    std::mt19937 rngSignal = makeRng(seed, RngStream::Signal);
    std::vector<uint8_t> randomsample = generateNoise(samples.size(), rngSignal);

    Channel ch(p, makeRng(seed, RngStream::Channel));
    std::cout << "Demo: " << samples.size() << " probek, p = " << p
              << " seed = " << seed << " bez kodowania\n\n";
    std::cout << " i  oryg  wyslane   odebrane  odtw  blad  flips\n";

    int totalFlips = 0;
    for (std::size_t i = 0; i < samples.size(); i++) {
        uint8_t original = (i > 8) ? randomsample[i] : samples[i];
        std::vector<bool> sent = toBits(original, 8);
        std::vector<bool> arrived = sent;            // kopia ktora kanal popsuje
        int flips = ch.corrupt(arrived);
        uint8_t received = fromBits(arrived);
        int err = std::abs(int(received) - int(original));
        totalFlips += flips;

        std::cout << std::setw(2) << i << "  " << std::setw(4) << int(original) << "  ";
        printBits(sent);
        std::cout << "  ";
        printBits(arrived);
        std::cout << "  " << std::setw(4) << int(received)
                  << "  " << std::setw(4) << err
                  << "  " << std::setw(5) << flips << '\n';
    }

    std::cout << "\nLacznie przeklamanych bitow: " << totalFlips
              << " z " << samples.size() * 8 << '\n';
}

static const char* codeName(Code c) {
    switch (c) {
        case Code::None:    return "brak";
        case Code::Hamming: return "Hamming";
        case Code::Rep3:    return "x3";
    }
    return "?";
}

// uzycie: app [plik.csv] [p] [seed]
// bez pliku: generuje sinusa, zapisuje do samples.csv i wczytuje go z powrotem
int main(int argc, char** argv) {
    try {
        std::string path = (argc > 1) ? argv[1] : "";
        double p        = (argc > 2) ? std::stod(argv[2]) : 0.05;
        uint32_t seed   = (argc > 3) ? static_cast<uint32_t>(std::stoul(argv[3])) : 674201;

        if (path.empty()) {
            path = "samples.csv";
            saveCsv(path, generateSine(1000, 50.0));
        }
        std::vector<uint8_t> samples = loadCsv(path);

        std::cout << "plik: " << path << ", probek: " << samples.size()
                  << ", p = " << p << ", seed = " << seed << "\n\n";
        std::cout << std::left  << std::setw(10) << "a" << std::setw(10) << "b"
                  << std::right << std::setw(6)  << "bity" << std::setw(12) << "zle probki"
                  << std::setw(12) << "sr. blad" << '\n';

        const Code codes[] = {Code::None, Code::Hamming, Code::Rep3};
        for (Code ca : codes) {
            for (Code cb : codes) {
                Strategy s{ca, cb};
                Channel ch(p, makeRng(seed, RngStream::Channel));

                int wrong = 0;
                long long sumError = 0;
                for (uint8_t v : samples) {
                    TransmitResult r = transmitSample(v, s, ch);
                    int e = absError(r.original, r.received);
                    if (e != 0) wrong++;
                    sumError += e;
                }

                double meanError = samples.empty() ? 0.0 : double(sumError) / samples.size();
                std::cout << std::left  << std::setw(10) << codeName(ca) << std::setw(10) << codeName(cb)
                          << std::right << std::setw(6)  << cost(s)
                          << std::setw(12) << wrong
                          << std::setw(12) << std::fixed << std::setprecision(3) << meanError << '\n';
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "blad: " << e.what() << '\n';
        return 1;
    }
    return 0;
}