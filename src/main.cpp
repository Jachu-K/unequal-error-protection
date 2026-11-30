#include <cstdint>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "codes.hpp"
#include "random.hpp"
#include "sample.hpp"
#include "signal_io.hpp"
#include "transmit.hpp"

constexpr uint32_t DEFAULT_SEED = 674201;

static const char* codeName(Code c) {
    switch (c) {
        case Code::None:    return "brak";
        case Code::Hamming: return "Hamming";
        case Code::Rep3:    return "x3";
    }
    return "?";
}

static void printUsage() {
    std::cout << "uzycie:\n"
                 "  app                                   sinus -> samples.csv -> symulacja (p = 0.05)\n"
                 "  app <plik.csv> [p] [seed]             symulacja na probkach z pliku\n"
                 "  app gen sine  <plik.csv> [n] [okres]  zapis sinusa do pliku\n"
                 "  app gen saw   <plik.csv> [n] [okres]  zapis pily do pliku\n"
                 "  app gen noise <plik.csv> [n] [seed]   zapis szumu do pliku\n";
}

// app gen <typ> <plik> [n] [okres|seed]
static void generateToFile(int argc, char** argv) {
    if (argc < 4) throw std::invalid_argument("gen: podaj typ (sine/saw/noise) i nazwe pliku");

    std::string type = argv[2];
    std::string path = argv[3];
    int n = (argc > 4) ? std::stoi(argv[4]) : 1000;

    std::vector<uint8_t> samples;
    if (type == "sine") {
        double period = (argc > 5) ? std::stod(argv[5]) : 50.0;
        samples = generateSine(n, period);
    } else if (type == "saw") {
        int period = (argc > 5) ? std::stoi(argv[5]) : 50;
        samples = generateSaw(n, period);
    } else if (type == "noise") {
        uint32_t seed = (argc > 5) ? static_cast<uint32_t>(std::stoul(argv[5])) : DEFAULT_SEED;
        std::mt19937 rng = makeRng(seed, RngStream::Signal);
        samples = generateNoise(n, rng);
    } else {
        throw std::invalid_argument("gen: nieznany typ '" + type + "' (dostepne: sine, saw, noise)");
    }

    saveCsv(path, samples);
    std::cout << "zapisano " << samples.size() << " probek (" << type << ") do " << path << '\n';
}

static void simulate(const std::string& path, double p, uint32_t seed) {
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
}

int main(int argc, char** argv) {
    try {
        std::string first = (argc > 1) ? argv[1] : "";

        if (first == "-h" || first == "--help") {
            printUsage();
        } else if (first == "gen") {
            generateToFile(argc, argv);
        } else if (first.empty()) {
            saveCsv("samples.csv", generateSine(1000, 50.0));
            simulate("samples.csv", 0.05, DEFAULT_SEED);
        } else {
            double p      = (argc > 2) ? std::stod(argv[2]) : 0.05;
            uint32_t seed = (argc > 3) ? static_cast<uint32_t>(std::stoul(argv[3])) : DEFAULT_SEED;
            simulate(first, p, seed);
        }
    } catch (const std::exception& e) {
        std::cerr << "blad: " << e.what() << "\n\n";
        printUsage();
        return 1;
    }
    return 0;
}