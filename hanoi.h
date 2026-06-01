#ifndef HANOI_H
#define HANOI_H

#include <vector>
#include <string>
#include <iostream>
#include <chrono>

// Represents the three pegs
struct Pegs {
    std::vector<int> A, B, C;  // A = source, B = auxiliary, C = destination
    int numDisks;

    explicit Pegs(int n);

    // Get peg by name character
    std::vector<int>& get(char peg);
    const std::vector<int>& get(char peg) const;

    // Print the full state of all three pegs
    void printState() const;
};

// Core recursive solver
// Moves n disks from 'src' to 'dst' using 'aux' as auxiliary
// Prints each move and peg state
void hanoi(int n, char src, char dst, char aux, Pegs& pegs, long long& moveCount);

// Benchmark: measure time for disk counts from 'start' to 'end' (no printing)
// Returns vector of (diskCount, durationMs) pairs
std::vector<std::pair<int, double>> benchmark(int start, int end);

#endif // HANOI_H
