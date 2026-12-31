# Minimum Spanning Tree with Union-Find (`DSAKruskal`)

Course Final Project (#21) for **Data Structures and Algorithms (`DASA240179E_01FIE`)** — Ho Chi Minh City University of Technology and Education (HCMUTE).

* **Team Members (Round 2):**
  * Nguyễn Võ Đăng Trình (`25110067`)
  * Trần Hải Nam (`25110045`)
* **Instructor:** Huỳnh Xuân Phụng
* **Language & Standard:** C++11 (`-std=c++11 -O2 -Wall -Wextra -Werror`)

---

## Features & Implemented Algorithms

* **Disjoint-Set Union (`src/UnionFind.{h,cpp}`):** Supports `UnionMode::ByRank` (default), `UnionMode::BySize`, and `UnionMode::Naive`, optional iterative Path Compression, component counting, and exact pointer-traversal instrumentation (`totalFindHops`).
* **Kruskal's Algorithm (`src/Kruskal.{h,cpp}`):**
  * Standard $O(E \log E)$ comparison sort (`solve`) with deterministic `(weight, from, to)` ordering.
  * Opt-in $O(E)$ **4-pass 8-bit LSD Radix Sort** (`solveRadix` / `sortEdgesRadix`) supporting signed 32-bit integer weights (`INT_MIN .. INT_MAX`) via sign-bit XOR (`^ 0x80000000u`) and byte-skipping.
  * Isolated benchmark entry point (`solveSortedUnchecked`) separating validation and sorting from the Union-Find pass.
  * Full **Minimum Spanning Forest (MSF)** support on disconnected graphs.
* **Prim's Algorithm (`src/Prim.{h,cpp}`):**
  * Sparse variant: Adjacency List + Binary Min-Heap (`solveHeap`), MSF-capable.
  * Dense variant: Adjacency Matrix (`long long` with `LLONG_MAX` sentinel, `MAX_MATRIX_VERTICES = 15000` OOM guard) + $O(V^2)$ linear scan (`solveMatrix`), MSF-capable.
* **Benchmarks & Real-World Dataset:**
  * `DSA_benchmark`: Kruskal (`std::sort` & `Radix`) vs. Prim-Heap vs. Prim-Matrix across $n \in \{1k, 10k, 100k\}$, adversarial dense $K_{2000}$, and a 17-point density crossover sweep (CSV export).
  * `DSA_find_benchmark`: Empirical Tarjan $O(\alpha(n))$ verification (`Naive` vs. `ByRank` vs. `ByRank+PC`) across `adversarial_chain`, `binomial_tree`, and `kruskal_mixed_4n` (CSV export).
  * Vietnam 20-city fiber backbone (`examples/round2/vietnam_cities.txt`, MST = `3,055 km`) and 23-vertex island extension (`examples/round2/vietnam_cities_msf.txt`, MSF = `3,215 km`, 3 components).
* **Automated Verification:** 6 independent CTest suites (`15,166` checks on macOS `clang++` / `15,151` on Linux `g++`, plus `103` exhaustive brute-force spanning-tree graph verifications).

---

## Repository Structure

```text
DSAKruskal/
├── CMakeLists.txt               # Cross-platform C++11 build + 6 CTest targets (+ optional Win32 GUI)
├── README.md                    # Build, CLI, test, and benchmark guide
├── src/
│   ├── Edge.h, Graph.h, MSTResult.h
│   ├── UnionFind.{h,cpp}        # ByRank / BySize / Naive + Path Compression + totalFindHops
│   ├── Kruskal.{h,cpp}          # std::sort + O(E) LSD Radix Sort + solveSortedUnchecked
│   ├── Prim.{h,cpp}             # Binary Min-Heap + Adjacency Matrix (both MSF-capable)
│   ├── GraphInput.{h,cpp}       # Strict parser & validator (MAX_VERTICES=1M, MAX_EDGES=20M)
│   ├── GraphGenerator.{h,cpp}   # Seeded generator using unordered_set<uint64_t> edge packing
│   ├── main.cpp                 # CLI supporting --algo kruskal|prim-heap|prim-matrix
│   ├── benchmark.cpp            # Scaling, adversarial K_2000, and density crossover harness
│   ├── find_benchmark.cpp       # Tarjan O(alpha(n)) pointer-hop benchmark harness
│   └── gui/                     # Optional Windows GDI+ visualizer (Round 1 baseline)
├── tests/
│   ├── test.cpp                 # Week 1 core checks (8 checks)
│   ├── week2_test.cpp           # Input validation & 250 random graphs (2,787 checks)
│   ├── week3_test.cpp           # Generator round-trip & boundaries (45 scenarios)
│   ├── brute_force_test.cpp     # Exhaustive spanning-tree oracle (3 fixtures + 100 random graphs)
│   ├── round2_week2_test.cpp    # DSU modes, Prim MSF, 5 fixtures, 60 random graphs (11,350 checks)
│   └── round2_week3_test.cpp    # Vietnam MST/MSF, disruptions, Radix extremes, K_40 (976 checks)
├── examples/round2/             # Hand-trace fixtures, disconnected cases, Vietnam city datasets
├── output/                      # Reproducible benchmark CSVs and matplotlib PNG plots
├── scripts/plot_week3.py        # Regenerates all 5 Week 3 plots from output/week3_*.csv
└── reports/
    ├── WEEK1_REPORT.md          # Understand, audit, hand traces, and plan
    ├── WEEK2_REPORT.md          # Core implementation, Prim MSF, and verification
    ├── WEEK3_REPORT.md          # Scaling/Tarjan benchmarks, Radix optimization, Cut Property proof
    ├── WEEK4_REPORT.md          # Defense Q&A, code mapping, individual reflections, 4-week AI log
    └── FINAL_REPORT.md          # Consolidated final technical report
```

---

## Build, Test & Run Instructions

### 1. Build & Run All 6 Automated Test Suites (CMake — macOS / Linux / Windows)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

*(Direct `clang++` / `g++` without CMake: compile the 5 core `.cpp` files in `src/` with `-std=c++11 -O2 -Wall -Wextra -Werror -Isrc` and link against `src/main.cpp`, `src/benchmark.cpp`, `src/find_benchmark.cpp`, or any file in `tests/`.)*

### 2. Run CLI Solver (`kruskal`, `prim-heap`, `prim-matrix`)

```bash
./build/DSA --algo kruskal < examples/round2/vietnam_cities.txt
./build/DSA --algo prim-heap < examples/round2/vietnam_cities.txt
./build/DSA --algo prim-matrix < examples/round2/vietnam_cities.txt
```

Expected output on all three solvers: `Selected edges: 19`, `Total weight: 3055`, `Components: 1`.

### 3. Reproduce Week 3 Benchmarks & Plots

```bash
./build/DSA_benchmark --mst output/week3_mst_benchmark.csv --crossover output/week3_crossover.csv --repeats 5
./build/DSA_find_benchmark output/week3_find_benchmark.csv --repeats 5
python3 scripts/plot_week3.py
```

*(Pass `--dense-cap 10000000` to `DSA_benchmark` on machines with >= 8 GB free RAM to scale dense benchmarks up to 10M edges.)*

### 4. Optional Windows GUI

```powershell
cmake -S . -B build
cmake --build build --target DSA_gui --config Release
.\build\DSA_gui.exe
```

---

## Weekly & Final Reports

* [Week 1 Report](reports/WEEK1_REPORT.md) — Codebase Audit, Hand Traces & Test Plan (`557f46f`)
* [Week 2 Report](reports/WEEK2_REPORT.md) — Union by Rank, Prim Heap/Matrix MSF & Cross-Validation (`week2` / `6e5007c`)
* [Week 3 Report](reports/WEEK3_REPORT.md) — Scaling/Crossover, Tarjan $O(\alpha(n))$, LSD Radix Sort, Vietnam Backbone & Cut Property Proof (`week3` / `1eac126`)
* [Week 4 Report](reports/WEEK4_REPORT.md) — Defense Q&A (10 Questions), Requirement-to-Code Mapping, Reflections & Unified 4-Week AI Log (`week4`)
* [Final Technical Report](reports/FINAL_REPORT.md) — Consolidated Architecture, Derived Complexity, Empirical Findings, Limitations & Syllabus Alignment
