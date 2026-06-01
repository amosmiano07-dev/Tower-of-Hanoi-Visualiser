# Project 17 — Tower of Hanoi Visualiser
**FEE 3132 — Data Structures & Algorithms**

---

## Files

| File | Purpose |
|------|---------|
| `hanoi.h` | Header: `Pegs` struct, `hanoi()`, `benchmark()` declarations |
| `hanoi.cpp` | Implementation: recursive solver, peg visualiser, benchmark |
| `main.cpp` | CLI demo application (`solve` and `bench` modes) |
| `tests.cpp` | Unit tests using `<cassert>` |
| `Makefile` | Build rules |

---

## Build

Requires **g++ with C++17** (or clang++ with `-std=c++17`).

```bash
# Build everything
make

# Or build manually
g++ -std=c++17 -Wall -O2 -o hanoi main.cpp hanoi.cpp
g++ -std=c++17 -Wall -O2 -o tests tests.cpp hanoi.cpp
```

---

## Run

### Visualise a solution

```bash
./hanoi solve <n>        # n = number of disks (1–20)

./hanoi solve 3          # shows every move + peg state for 3 disks
./hanoi solve 5
```

### Benchmark scaling (5 to 20 disks)

```bash
./hanoi bench <start> <end>

./hanoi bench 5 20       # times n = 5, 6, ..., 20
./hanoi bench 18 25      # useful for seeing the doubling ratio clearly
```

### Run unit tests

```bash
make test
# or
./tests
```

---

## Complexity

| Measure | Bound |
|---------|-------|
| Moves | Θ(2ⁿ) — exactly 2ⁿ − 1 |
| Time | Θ(2ⁿ) |
| Call-stack depth | Θ(n) |
| Auxiliary space | Θ(n) |

The recurrence is **T(n) = 2T(n−1) + 1**, which solves to T(n) = 2ⁿ − 1.
