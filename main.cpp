#include "hanoi.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <stdexcept>

static void printUsage(const char* prog) {
    std::cout << "Usage:\n"
              << "  " << prog << " solve <n>          Visualise Tower of Hanoi for n disks\n"
              << "  " << prog << " bench <start> <end> Benchmark disk counts from start to end\n\n"
              << "Examples:\n"
              << "  " << prog << " solve 4\n"
              << "  " << prog << " bench 5 20\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string mode = argv[1];

    // ── SOLVE MODE ────────────────────────────────────────────
    if (mode == "solve") {
        if (argc < 3) {
            std::cerr << "Error: 'solve' requires a disk count.\n";
            printUsage(argv[0]);
            return 1;
        }

        int n = std::atoi(argv[2]);
        if (n < 1 || n > 20) {
            std::cerr << "Error: disk count must be between 1 and 20.\n";
            return 1;
        }

        std::cout << "\n=== Tower of Hanoi: " << n << " disk"
                  << (n == 1 ? "" : "s") << " ===\n\n";
        std::cout << "Initial state:\n";

        Pegs pegs(n);
        pegs.printState();

        long long moveCount = 0;
        hanoi(n, 'A', 'C', 'B', pegs, moveCount);

        std::cout << "\nDone! Total moves: " << moveCount
                  << "  (theoretical: 2^" << n << " - 1 = "
                  << ((1LL << n) - 1) << ")\n\n";

    // ── BENCH MODE ────────────────────────────────────────────
    } else if (mode == "bench") {
        if (argc < 4) {
            std::cerr << "Error: 'bench' requires <start> and <end>.\n";
            printUsage(argv[0]);
            return 1;
        }

        int start = std::atoi(argv[2]);
        int end   = std::atoi(argv[3]);

        if (start < 1 || end < start || end > 30) {
            std::cerr << "Error: need 1 <= start <= end <= 30.\n";
            return 1;
        }

        std::cout << "\n=== Tower of Hanoi Benchmark ===\n\n"
                  << std::left
                  << std::setw(8)  << "Disks"
                  << std::setw(18) << "Moves (2^n - 1)"
                  << std::setw(14) << "Time (ms)"
                  << "Ratio (T_n / T_{n-1})\n"
                  << std::string(60, '-') << '\n';

        auto results = benchmark(start, end);
        double prevTime = -1.0;

        for (auto& [n, ms] : results) {
            long long moves = (1LL << n) - 1;
            std::cout << std::left
                      << std::setw(8)  << n
                      << std::setw(18) << moves
                      << std::setw(14) << std::fixed << std::setprecision(3) << ms;

            if (prevTime > 0.0 && prevTime > 1e-9)
                std::cout << std::fixed << std::setprecision(3) << (ms / prevTime);
            else
                std::cout << "-";

            std::cout << '\n';
            prevTime = ms;
        }

        std::cout << '\n'
                  << "Expected ratio: ~2.0 per additional disk (O(2^n) growth)\n\n";

    } else {
        std::cerr << "Unknown mode: " << mode << "\n";
        printUsage(argv[0]);
        return 1;
    }

    return 0;
}
