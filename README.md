# Minimum Spanning Tree with Union-Find (`DSAKruskal`)

Course project (#21) for **Data Structures and Algorithms (`DASA240179E_01FIE`)**, implementing Kruskal's algorithm with Union-Find (`ByRank`, `BySize`, `Naive`, Path Compression, and optional $O(E)$ LSD Radix Sort), Prim's algorithm (Binary Min-Heap + Adjacency Matrix with MSF support), automated verification suites, and Week 3 scaling/Tarjan benchmarks.

## Build & Run (macOS / Linux / Windows with CMake + C++11)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

### Run CLI Solver (`kruskal`, `prim-heap`, `prim-matrix`)

```bash
./build/DSA --algo kruskal < examples/round2/vietnam_cities.txt
./build/DSA --algo prim-heap < examples/round2/vietnam_cities.txt
./build/DSA --algo prim-matrix < examples/round2/vietnam_cities.txt
```

### Run Week 3 Benchmarks & Plots

```bash
./build/DSA_benchmark --mst output/week3_mst_benchmark.csv --crossover output/week3_crossover.csv --repeats 5
./build/DSA_find_benchmark output/week3_find_benchmark.csv --repeats 5
python3 scripts/plot_week3.py
```

### Windows GUI (CLion / PowerShell)

```powershell
cmake -S . -B build
cmake --build build --target DSA_gui --config Release
.\build\DSA_gui.exe
```
