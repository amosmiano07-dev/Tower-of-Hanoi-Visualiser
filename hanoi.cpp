#include "hanoi.h"
#include <iomanip>
#include <stdexcept>

// ─────────────────────────────────────────────
// Pegs: constructor and helpers
// ─────────────────────────────────────────────

Pegs::Pegs(int n) : numDisks(n) {
    // Load peg A with disks n, n-1, ..., 1 (largest at bottom)
    for (int i = n; i >= 1; --i)
        A.push_back(i);
}

std::vector<int>& Pegs::get(char peg) {
    switch (peg) {
        case 'A': return A;
        case 'B': return B;
        case 'C': return C;
        default: throw std::invalid_argument("Invalid peg name");
    }
}

const std::vector<int>& Pegs::get(char peg) const {
    switch (peg) {
        case 'A': return A;
        case 'B': return B;
        case 'C': return C;
        default: throw std::invalid_argument("Invalid peg name");
    }
}

// ─────────────────────────────────────────────
// printState: visualise all three pegs
// ─────────────────────────────────────────────

void Pegs::printState() const {
    int width = numDisks * 2 + 1;   // max disk visual width

    // Print from top row (numDisks) down to bottom row (1)
    for (int row = numDisks; row >= 1; --row) {
        for (char peg : {'A', 'B', 'C'}) {
            const std::vector<int>& p = get(peg);
            // row 1 = bottom-most slot; p[0] is the bottom disk
            int diskSize = (row <= (int)p.size()) ? p[row - 1] : 0;

            if (diskSize == 0) {
                // Empty slot: just the pole character
                std::string spaces(width / 2, ' ');
                std::cout << spaces << '|' << spaces << "  ";
            } else {
                int padLen = (width - diskSize * 2 + 1) / 2;
                std::string pad(padLen, ' ');
                std::string disk(diskSize * 2 - 1, '=');
                std::cout << pad << '[' << disk << ']' << pad << "  ";
            }
        }
        std::cout << '\n';
    }

    // Base line
    std::string base(width, '-');
    std::cout << base << "  " << base << "  " << base << '\n';

    // Peg labels
    int labelPos = width / 2;
    std::string labelPad(labelPos, ' ');
    std::cout << labelPad << 'A' << labelPad << "  "
              << labelPad << 'B' << labelPad << "  "
              << labelPad << 'C' << labelPad << "\n\n";
}

// ─────────────────────────────────────────────
// hanoi: recursive solver
// ─────────────────────────────────────────────

void hanoi(int n, char src, char dst, char aux, Pegs& pegs, long long& moveCount) {
    if (n == 0) return;

    // Move top n-1 disks from src to aux, using dst
    hanoi(n - 1, src, aux, dst, pegs, moveCount);

    // Move the nth (largest remaining) disk from src to dst
    std::vector<int>& srcPeg = pegs.get(src);
    std::vector<int>& dstPeg = pegs.get(dst);
    int disk = srcPeg.back();
    srcPeg.pop_back();
    dstPeg.push_back(disk);
    ++moveCount;

    std::cout << "Move " << std::setw(6) << moveCount
              << ": disk " << disk
              << "  |  " << src << " --> " << dst << '\n';
    pegs.printState();

    // Move those n-1 disks from aux to dst, using src
    hanoi(n - 1, aux, dst, src, pegs, moveCount);
}

// ─────────────────────────────────────────────
// benchmark: silent run, timing only
// ─────────────────────────────────────────────

// Silent recursive helper (no output, no peg tracking)
static void hanoiSilent(int n, char src, char dst, char aux, long long& moveCount) {
    if (n == 0) return;
    hanoiSilent(n - 1, src, aux, dst, moveCount);
    ++moveCount;
    hanoiSilent(n - 1, aux, dst, src, moveCount);
}

std::vector<std::pair<int, double>> benchmark(int start, int end) {
    std::vector<std::pair<int, double>> results;

    for (int n = start; n <= end; ++n) {
        long long moves = 0;
        auto t0 = std::chrono::high_resolution_clock::now();
        hanoiSilent(n, 'A', 'C', 'B', moves);
        auto t1 = std::chrono::high_resolution_clock::now();

        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        results.push_back({n, ms});
    }

    return results;
}
