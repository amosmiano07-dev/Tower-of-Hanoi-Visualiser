#include "hanoi.h"
#include <cassert>
#include <iostream>
#include <vector>
#include <algorithm>

// ─── helpers ───────────────────────────────────────────────────────────────

// Run hanoi silently and return move count
static long long countMoves(int n) {
    // The formula 2^n - 1 is exact; verify solver matches it
    long long moves = 0;

    // Use a Pegs object to actually run the algorithm
    Pegs pegs(n);

    // Redirect stdout temporarily so printState doesn't flood output
    std::streambuf* oldBuf = std::cout.rdbuf(nullptr);
    hanoi(n, 'A', 'C', 'B', pegs, moves);
    std::cout.rdbuf(oldBuf);

    return moves;
}

// Check that all disks are on peg C in correct order after solving
static bool allOnC(int n) {
    Pegs pegs(n);
    long long moves = 0;
    std::streambuf* old = std::cout.rdbuf(nullptr);
    hanoi(n, 'A', 'C', 'B', pegs, moves);
    std::cout.rdbuf(old);

    if ((int)pegs.C.size() != n) return false;
    if (!pegs.A.empty() || !pegs.B.empty()) return false;

    // pegs.C should be [n, n-1, ..., 1] (largest at index 0 = bottom)
    for (int i = 0; i < n; ++i)
        if (pegs.C[i] != n - i) return false;

    return true;
}

// ─── tests ─────────────────────────────────────────────────────────────────

void test_move_count_matches_formula() {
    // For n disks the minimum number of moves is exactly 2^n - 1
    for (int n = 1; n <= 15; ++n) {
        long long expected = (1LL << n) - 1;
        long long actual   = countMoves(n);
        assert(actual == expected && "Move count must equal 2^n - 1");
    }
    std::cout << "[PASS] move count matches 2^n - 1 for n = 1..15\n";
}

void test_correct_final_state() {
    // After solving, all disks must be on peg C in sorted order
    for (int n = 1; n <= 10; ++n) {
        assert(allOnC(n) && "All disks must end on peg C in correct order");
    }
    std::cout << "[PASS] final state correct (all disks on C) for n = 1..10\n";
}

void test_single_disk() {
    long long moves = countMoves(1);
    assert(moves == 1 && "Single disk: exactly 1 move");
    std::cout << "[PASS] single disk: 1 move\n";
}

void test_two_disks() {
    long long moves = countMoves(2);
    assert(moves == 3 && "Two disks: exactly 3 moves");
    std::cout << "[PASS] two disks: 3 moves\n";
}

void test_three_disks() {
    long long moves = countMoves(3);
    assert(moves == 7 && "Three disks: exactly 7 moves");
    std::cout << "[PASS] three disks: 7 moves\n";
}

void test_pegs_get_valid() {
    Pegs p(3);
    // Should not throw for valid peg names
    try {
        p.get('A');
        p.get('B');
        p.get('C');
        std::cout << "[PASS] Pegs::get valid names do not throw\n";
    } catch (...) {
        assert(false && "Pegs::get threw for valid peg name");
    }
}

void test_pegs_get_invalid() {
    Pegs p(3);
    bool threw = false;
    try { p.get('X'); }
    catch (const std::invalid_argument&) { threw = true; }
    assert(threw && "Pegs::get must throw for invalid peg name");
    std::cout << "[PASS] Pegs::get throws std::invalid_argument for bad peg\n";
}

void test_initial_state() {
    int n = 5;
    Pegs p(n);
    // Peg A should hold disks [5,4,3,2,1] bottom to top
    assert((int)p.A.size() == n);
    for (int i = 0; i < n; ++i)
        assert(p.A[i] == n - i);
    assert(p.B.empty());
    assert(p.C.empty());
    std::cout << "[PASS] initial state: " << n << " disks on A, B and C empty\n";
}

void test_benchmark_returns_correct_count() {
    auto results = benchmark(5, 10);
    assert(results.size() == 6 && "benchmark(5,10) should return 6 results");
    for (int i = 0; i < (int)results.size(); ++i) {
        assert(results[i].first == 5 + i && "disk counts must be sequential");
        assert(results[i].second >= 0.0  && "timing must be non-negative");
    }
    std::cout << "[PASS] benchmark returns correct count and non-negative times\n";
}

void test_benchmark_times_double() {
    // Each additional disk roughly doubles the time.
    // Verify the ratio is between 1.5 and 2.5 for n in [18, 20]
    // (smaller n can be noisy due to OS scheduling)
    auto results = benchmark(18, 22);
    for (int i = 1; i < (int)results.size(); ++i) {
        double prev = results[i - 1].second;
        double curr = results[i].second;
        if (prev > 1.0) { // skip if previous run was < 1 ms (too fast to measure reliably)
            double ratio = curr / prev;
            assert(ratio > 1.5 && ratio < 3.0 && "time ratio per disk should be ~2");
        }
    }
    std::cout << "[PASS] benchmark time roughly doubles per disk (n=18..22)\n";
}

// Stress test: run for n=20 and verify move count
void test_stress_n20() {
    long long moves = countMoves(20);
    assert(moves == (1LL << 20) - 1);
    std::cout << "[PASS] stress test n=20: moves = " << moves << "\n";
}

// ─── main ──────────────────────────────────────────────────────────────────

int main() {
    std::cout << "\n=== Tower of Hanoi Unit Tests ===\n\n";

    test_single_disk();
    test_two_disks();
    test_three_disks();
    test_move_count_matches_formula();
    test_correct_final_state();
    test_pegs_get_valid();
    test_pegs_get_invalid();
    test_initial_state();
    test_benchmark_returns_correct_count();
    test_benchmark_times_double();
    test_stress_n20();

    std::cout << "\nAll tests passed!\n\n";
    return 0;
}
