# Week 3 Report: Features, Experiments, Benchmarks & Formal Correctness Proof

* **Course:** Data Structures and Algorithms (`DASA240179E_01FIE`)
* **Instructor:** Huỳnh Xuân Phụng
* **Project (#21):** Minimum Spanning Tree with Union-Find (Kruskal's Algorithm) — Final Round
* **Team Members (Round 2):**
  * Member 1: Nguyễn Võ Đăng Trình — Student ID: `25110067`
  * Member 2: Trần Hải Nam — Student ID: `25110045`
* **Submission Date:** `2026-12-25`
* **Repository:** https://github.com/HaiNamTran112/DSAKruskal
* **Week 3 Release Tag:** `week3`

---

## 1. Summary of Completed Work & Commit Traceability

Following the instructor's Week 2 approval and Week 3 action items, we completed all experimental benchmarks, adversarial stress tests, real-world modeling, optimization testing, and formal correctness proofs:

1. **Kruskal vs. Prim-Heap vs. Prim-Matrix Scaling, Adversarial & Crossover Benchmark (`src/benchmark.cpp`):** Measured median runtime across 5 trials (+1 warm-up) at $n \in \{1{,}000;\ 10{,}000;\ 100{,}000\}$ (sparse & dense), added an adversarial complete graph (`n2k_adversarial_dense`, $V = 2{,}000,\ E = 1{,}999{,}000$) that forces worst-case $\Theta(E)$ heap insertions in `Prim-Heap`, and executed a 17-point density sweep at $n = 2{,}000$ ($0.5\% \to 90\%$) and $n = 5{,}000$ ($0.2\% \to 16\%$), exporting `output/week3_mst_benchmark.csv` and `output/week3_crossover.csv`.
2. **Tarjan $O(\alpha(n))$ Experimental Verification (`src/find_benchmark.cpp`):** Benchmarked `Naive`, `ByRank` (no path compression), and `ByRank+PC` via exact pointer traversals (`totalFindHops`) across `adversarial_chain`, `binomial_tree`, and `kruskal_mixed_4n` workloads up to $n = 100{,}000$, exporting `output/week3_find_benchmark.csv`.
3. **Week 3 Optimization Attempted — $O(E)$ LSD Radix Sort (`src/Kruskal.{h,cpp}`):** Implemented a 4-pass 8-bit LSD Radix Sort on 32-bit signed edge weights (`Kruskal::sortEdgesRadix` / `solveRadix`) with sign-bit flipping (`^ 0x80000000u`) and byte-skipping, measured head-to-head against `std::sort`.
4. **Real-World Application — Vietnam Inter-City Fiber Backbone (`examples/round2/vietnam_cities*.txt`):** Modeled a 20-city national backbone (35 corridors, MST = `3,055 km`), two single-link disruption scenarios, and a 23-vertex island extension (`3` components, MSF = `3,215 km`), verified across all 4 solvers in `tests/round2_week3_test.cpp` (`976` checks).
5. **Formal Proof & Visualization (`scripts/plot_week3.py`, `output/week3_plots/`):** Wrote the Cut Property / Exchange Argument correctness proof and generated 5 reproducible plots directly from the CSV outputs.

### Commit Breakdown

| # | Deliverable / Week 3 Item | Owner | Key Files Changed | Commit |
| :---: | :--- | :--- | :--- | :---: |
| 1 | Add $O(E)$ 4-pass 8-bit LSD Radix Sort optimization (`sortEdgesRadix`, `solveRadix`, `isSortedByWeight`) | Nguyễn Võ Đăng Trình (`25110067`) | `src/Kruskal.h`, `src/Kruskal.cpp` | [`1edb851`](https://github.com/HaiNamTran112/DSAKruskal/commit/1edb851) |
| 2 | Upgrade `src/benchmark.cpp` for Kruskal vs. Prim-Heap vs. Prim-Matrix scaling, adversarial dense case, crossover sweep, OOM guard, and CSV export | Nguyễn Võ Đăng Trình (`25110067`) | `src/benchmark.cpp`, `output/week3_mst_benchmark.csv`, `output/week3_crossover.csv` | [`89d4c13`](https://github.com/HaiNamTran112/DSAKruskal/commit/89d4c13) |
| 3 | Upgrade `src/find_benchmark.cpp` for `Naive` / `ByRank` / `ByRank+PC` Tarjan hop verification across adversarial & mixed workloads | Trần Hải Nam (`25110045`) | `src/find_benchmark.cpp`, `output/week3_find_benchmark.csv` | [`6d2bbc6`](https://github.com/HaiNamTran112/DSAKruskal/commit/6d2bbc6) |
| 4 | Add Vietnam 20-city MST & 23-vertex island MSF fixtures, `tests/round2_week3_test.cpp`, `CMakeLists.txt`, `scripts/plot_week3.py`, and `README.md` | Trần Hải Nam (`25110045`) | `examples/round2/vietnam_cities*.txt`, `tests/round2_week3_test.cpp`, `CMakeLists.txt`, `scripts/plot_week3.py`, `README.md` | [`49ed10a`](https://github.com/HaiNamTran112/DSAKruskal/commit/49ed10a) |
| 5 | Add Week 3 plots, `reports/WEEK3_REPORT.md` (proof, hand traces, false starts, teach-back, AI log), and release tag `week3` | Both members | `output/week3_plots/*.png`, `reports/WEEK3_REPORT.md` | [`week3`](https://github.com/HaiNamTran112/DSAKruskal/tree/week3) |

---

## 2. Benchmark 1: Kruskal vs. Prim-Heap vs. Prim-Matrix & Crossover Analysis

### 2.1. Experimental Setup & Timing Discipline

* **Compiler & Flags:** Compiled with strict `-std=c++11 -O2 -Wall -Wextra -Werror` (zero warnings across all 10 targets; verified under both Linux `g++ 12.2` and macOS `clang++` with `CMakeLists.txt`).
* **Measurement Protocol:** 1 warm-up trial + **5 measured trials** (`--repeats 5`), reporting the **median** runtime in milliseconds (`std::chrono::steady_clock`). Graph generation (`generateGraph`) and cloning of `original` run strictly outside timed sections.
* **Separated Timing Regions:**
  * **Kruskal (`std::sort`):** `kruskal_std_sort_ms` (edge sort) + `kruskal_dsu_ms` (`solveSortedUnchecked`) = `kruskal_std_total_ms`.
  * **Kruskal (`Radix`):** `kruskal_radix_sort_ms` (`sortEdgesRadix`) + `kruskal_dsu_ms` = `kruskal_radix_total_ms`.
  * **Prim-Heap:** `prim_heap_build_ms` (`buildAdjacencyList`) + `prim_heap_solve_ms` (`solveHeapFromAdjacency`) = `prim_heap_total_ms`.
  * **Prim-Matrix:** `prim_matrix_build_ms` (`buildAdjacencyMatrix`) + `prim_matrix_solve_ms` (`solveMatrixFromMatrix`) = `prim_matrix_total_ms`.
* **OOM Safety Guard & `--dense-cap` Policy:**
  * A $100{,}000 \times 100{,}000$ `long long` adjacency matrix requires $10^{10} \times 8\text{ B} = 80\text{ GB}$ RAM. `Prim::MAX_MATRIX_VERTICES = 15000` prevents crashes; `n100k` rows record `SKIPPED_OOM_LIMIT` (`NA`) for Prim-Matrix.
  * Although `GraphInput::MAX_EDGES = 20,000,000` (verified in Week 2), `DSA_benchmark` defaults to `--dense-cap 2000000` so the full 24-case suite finishes in under 90 seconds on standard laptops and CI containers. Users on machines with $\ge 8\text{ GB}$ free RAM can scale dense cases up to 20M edges via `--dense-cap 10000000` or `--dense-cap 20000000`.
* **Cross-Validation:** Every timed trial asserts identical `totalWeight`, `componentCount`, `edges.size()`, and `hasSpanningTree` across all executed solvers.

### 2.2. Main Scaling & Adversarial Results (`output/week3_mst_benchmark.csv`, median of 5 runs)

| Case | $V$ | $E$ | Density | Kruskal `std::sort` Total (Sort / DSU) | Kruskal `Radix` Total (Sort) | Prim-Heap Total (Build / Solve) | Prim-Matrix Total (Build / Solve) | Fastest Classic (End-to-End / Core) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `n1k_sparse` | 1,000 | 4,000 | 0.80% | **0.44 ms** (0.36 / 0.07) | **0.28 ms** (0.22) | 0.62 ms (0.31 / 0.32) | 4.56 ms (0.75 / 3.55) | Kruskal / Prim-Heap |
| `n1k_dense_80pct` | 1,000 | 400,000 | 80.08% | 68.82 ms (68.73 / 0.08) | 27.30 ms (27.20) | 18.09 ms (12.88 / 5.16) | **13.03 ms** (8.00 / **4.22**) | **Prim-Matrix / Prim-Matrix** |
| **`n2k_adversarial_dense`** | **2,000** | **1,999,000** | **100.00%** | 212.93 ms (212.88 / 0.04) | 81.31 ms (81.23) | **377.83 ms** (50.83 / **328.68**) | **48.66 ms** (32.28 / **16.07**) | **Prim-Matrix / Prim-Matrix** |
| `n10k_sparse` | 10,000 | 40,000 | 0.08% | **5.82 ms** (4.83 / 0.98) | **2.92 ms** (2.06) | 8.43 ms (3.87 / 4.45) | 867.31 ms (192.36 / 673.96) | Kruskal / Prim-Heap |
| `n10k_dense` | 10,000 | 2,000,000 | 4.00% | 360.76 ms (359.60 / 1.17) | **148.67 ms** (147.36) | **162.76 ms** (112.32 / 50.44) | 978.72 ms (270.74 / 714.81) | Prim-Heap / Prim-Heap |
| `n100k_sparse` | 100,000 | 400,000 | 0.008% | **77.40 ms** (64.45 / 12.70) | **40.71 ms** (26.29) | 254.05 ms (129.61 / 119.58) | `NA` (80 GB OOM) | Kruskal / Kruskal |
| `n100k_dense_capped` | 100,000 | 2,000,000 | 0.04% | **336.16 ms** (323.65 / 13.13) | **138.85 ms** (125.84) | 500.16 ms (311.67 / 200.68) | `NA` (80 GB OOM) | Kruskal / Prim-Heap |

### 2.3. Crossover Density Sweep (`output/week3_crossover.csv`)

#### $V = 2{,}000$ ($E \in [9{,}995;\ 1{,}799{,}100]$, Density $0.5\% \to 90.0\%$)

| Density | $E$ | Avg Deg ($2E/V$) | Kruskal `std::sort` (ms) | Kruskal `Radix` (ms) | Prim-Heap Total (ms) | Prim-Heap Solve (ms) | Prim-Matrix Total (ms) | Prim-Matrix Solve (ms) |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 0.5% | 9,995 | 10 | **1.18** | 0.37 | 1.85 | 0.99 | 40.20 | 34.79 |
| 1.0% | 19,990 | 20 | **2.39** | 0.70 | 5.80 | 2.48 | 39.70 | 34.90 |
| **2.0%** | **39,980** | **40** | 5.32 | 1.33 | **5.19** | **2.33** | 45.50 | 35.67 |
| 5.0% | 99,950 | 100 | 16.45 | 4.27 | **9.21** | **3.43** | 46.49 | 36.89 |
| 10.0% | 199,900 | 200 | 30.37 | 9.42 | **15.74** | **5.06** | 52.17 | 35.27 |
| **20.0%** | **399,800** | **400** | 70.15 | 24.11 | **33.75** | **7.81** | 65.17 | 35.02 |
| 35.0% | 699,650 | 700 | 114.09 | 53.96 | **55.74** | **11.83** | 130.03 | 34.37 |
| 50.0% | 999,500 | 1,000 | 173.66 | 60.71 | **62.12** | **15.88** | 108.84 | 36.98 |
| 70.0% | 1,399,300 | 1,400 | 234.57 | 118.22 | **82.52** | **20.72** | 224.01 | 36.03 |
| 90.0% | 1,799,100 | 1,800 | 305.97 | 167.09 | **121.37** | **24.11** | 261.82 | 34.62 |

#### $V = 5{,}000$ ($E \in [24{,}995;\ 1{,}999{,}600]$, Density $0.2\% \to 16.0\%$)

| Density | $E$ | Avg Deg ($2E/V$) | Kruskal `std::sort` (ms) | Kruskal `Radix` (ms) | Prim-Heap Total (ms) | Prim-Heap Solve (ms) | Prim-Matrix Total (ms) | Prim-Matrix Solve (ms) |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 0.2% | 24,995 | 10 | **3.08** | 0.94 | 6.97 | 3.07 | 316.31 | 215.84 |
| **0.5%** | **62,488** | **25** | 7.27 | 1.86 | **6.56** | **3.47** | 245.77 | 178.97 |
| 1.0% | 124,975 | 50 | 15.44 | 4.86 | **9.78** | **4.72** | 248.13 | 182.09 |
| 2.0% | 249,950 | 100 | 33.29 | 8.84 | **15.39** | **6.39** | 256.16 | 185.21 |
| 5.0% | 624,875 | 250 | 94.75 | 35.57 | **47.46** | **14.56** | 348.86 | 207.88 |
| 10.0% | 1,249,750 | 500 | 178.05 | 47.44 | **59.84** | **18.66** | 314.35 | 183.67 |
| 16.0% | 1,999,600 | 800 | 301.66 | 92.45 | **119.98** | **29.70** | 389.02 | 185.49 |

![Crossover Sweep at V=2000](../output/week3_plots/crossover_n2000.png)

![Crossover Sweep at V=5000](../output/week3_plots/crossover_n5000.png)

### 2.4. Crossover Points & Expected-Case vs. Worst-Case Dense Analysis

1. **Kruskal (`std::sort`) vs. Prim-Heap Crossover:**
   * At $V = 2{,}000$, end-to-end crossover occurs at **$d \approx 1.8\%\text{–}2.0\%$** ($E \approx 40{,}000$, average degree $\bar{d} \approx 40$).
   * At $V = 5{,}000$, end-to-end crossover occurs at **$d \approx 0.45\%\text{–}0.50\%$** ($E \approx 62{,}500$, average degree $\bar{d} \approx 25$).
   * **Why average degree governs the crossover:** Kruskal always sorts all $E$ edges upfront in $O(E \log E)$ regardless of early DSU termination (at `n1k_dense_80pct`, sorting consumes **99.88%** of Kruskal's time: `68.73 ms` vs `0.08 ms` DSU). Below $\bar{d} \approx 25\text{–}40$ (including `n100k_sparse` with $\bar{d}=8$ and `n100k_dense_capped` with $\bar{d}=40$ when adjacency-list construction is included), Kruskal wins end-to-end; above that threshold, Prim-Heap beats classic Kruskal by 2–2.5×.
2. **Kruskal (`std::sort`) vs. Prim-Matrix Crossover:**
   * `prim_matrix_solve_ms` stays flat across densities (`34.4–37.0 ms` at $V = 2{,}000$ in the sweep and `179–216 ms` at $V = 5{,}000$), confirming $\Theta(V^2)$.
   * At $V = 2{,}000$, `Prim-Matrix (core)` overtakes Kruskal (`std::sort`) at **$d \approx 11\%\text{–}12\%$** ($E \approx 230{,}000$); end-to-end (`build + solve`), it overtakes Kruskal at **$d \approx 18\%\text{–}20\%$** (`65.17 ms` vs `70.15 ms`).
3. **Resolving the Empirical Surprise — Random Dense vs. Adversarial Dense (`n2k_adversarial_dense`):**
   * *Surprise on random dense graphs:* At $V = 2{,}000,\ d = 90\%$ ($E = 1.80\text{M}$), `Prim-Heap (solve)` (`24.11 ms`) still beat `Prim-Matrix (solve)` (`34.62 ms`) even though worst-case theory predicts $O(V^2) < O(E \log V)$. Why? In `src/Prim.cpp` (line 117), `minHeap.push()` fires **only when** `weight < bestWeight[next]`. On uniform random edge weights, the $k$-th edge inspected to an unvisited vertex achieves a new minimum with probability $1/k$, so the expected total number of heap insertions is $O(V \ln V)$ rather than $\Theta(E)$ — making Prim-Heap effectively **expected $O(E + V \log^2 V)$**.
   * *Proving the theoretical worst-case flip:* To test whether our hypothesis was right, we constructed `generateAdversarialPrimHeapDense(2000)` — a complete graph $K_{2000}$ ($E = 1{,}999{,}000$) where spine edges $(i, i+1)$ have weight `1` (forcing Prim to visit vertices in order $0, 1, \dots, V-1$) and non-spine edges $(i, j)$ ($j > i+1$) have strictly decreasing weight $(V - i) + 10$. Every single edge beats `bestWeight[j]`, forcing all $E \approx 2{,}000{,}000$ heap pushes and pops.
   * *Measured result:* `Prim-Heap (solve)` exploded **13.6×** from `24.11 ms` to **`328.68 ms`** (`377.83 ms` total), whereas `Prim-Matrix (solve)` stayed completely immune at **`16.07 ms`** (`48.66 ms` total) — making **Prim-Matrix 20.5× faster in core solve time and 7.8× faster end-to-end** than Prim-Heap! (Even at $V = 1{,}000,\ d = 80\%$ where the 8 MB matrix fits inside L3 cache, `Prim-Matrix` already beat `Prim-Heap`: `13.03 ms` vs `18.09 ms`.)

![Random Dense vs Adversarial Dense](../output/week3_plots/adversarial_vs_random_dense.png)

---

## 3. Benchmark 2: Verifying Tarjan's $O(\alpha(n))$ Bound (`src/find_benchmark.cpp`)

To test `UnionFind::findRoot()` across `Naive`, `ByRank` (no path compression), and `ByRank+PC`, we measured exact pointer traversals (`totalFindHops`) and median latency per find across three complementary workloads (`output/week3_find_benchmark.csv`):

| Workload | $n$ | `find` Calls | `Naive` Avg Hops (ns/find) | `ByRank` Avg Hops (ns/find) | `ByRank+PC` Avg Hops (ns/find) | Observed Regime |
| :--- | ---: | ---: | ---: | ---: | ---: | :--- |
| `adversarial_chain` | 1,000 | 1,000 | 500.31 (1,273.5) | 1.0000 (4.0) | **1.0000** (3.6) | Naive $\Theta(n)$ |
| `adversarial_chain` | 10,000 | 1,000 | 5,007.50 (11,830.0) | 1.0000 (5.1) | **1.0000** (5.3) | Naive $\Theta(n)$ |
| `adversarial_chain` | 100,000 | 1,000 | **50,079.42** (128,932.4) | 1.0000 (91.5) | **1.0000** (75.2) | **50,079×** hop blowup |
| `binomial_tree` | 1,000 | 100,000 | 4.9301 (23.4) | 4.9301 (20.9) | **1.0089** (3.3) | ByRank $\Theta(\log n)$ |
| `binomial_tree` | 10,000 | 100,000 | 6.4492 (25.8) | 6.4492 (36.3) | **1.0997** (4.8) | ByRank $\approx \frac{1}{2}\log_2 n$ |
| `binomial_tree` | 100,000 | 100,000 | 8.1437 (54.1) | 8.1437 (42.4) | **1.7787** (18.3) | PC flattens depth |
| `kruskal_mixed_4n` | 1,000 | 8,000 | 93.9843 (254.5) | 1.6329 (25.8) | **0.9345** (12.3) | Mixed random unions |
| `kruskal_mixed_4n` | 5,000 | 40,000 | 443.5181 (1,115.4) | 1.7497 (21.8) | **0.9373** (11.9) | Naive grows $\approx 0.09n$ |
| `kruskal_mixed_4n` | 10,000 | 80,000 | **928.8203** (3,265.7) | 1.7781 (19.0) | **0.9413** (8.4) | **987×** fewer hops |
| `kruskal_mixed_4n` | 50,000 | 400,000 | `SKIPPED_QUADRATIC_TIME` | 1.8079 (24.9) | **0.9406** (8.9) | Flat $O(\alpha(n))$ |
| `kruskal_mixed_4n` | 100,000 | 800,000 | `SKIPPED_QUADRATIC_TIME`* | 1.8042 (27.2) | **0.9408** (13.3) | **+0.7% across 100× $n$** |

*\*Note on `Naive` at $n = 100{,}000$ in `kruskal_mixed_4n`:* In an isolated timing probe before adding `NAIVE_MIXED_MAX_N = 10000`, a **single** run of `Naive` on $400{,}000$ random `unite()` calls took **`92,097.7 ms` (~92.1 s)** and executed **`7,111,058,761` hops** ($\approx 8{,}889$ hops/find).

![Tarjan Union-Find Verification](../output/week3_plots/find_hops_tarjan.png)

### Interpretation Against Tarjan's Theorem

* **Why `Naive` and `ByRank` have identical hop counts on `binomial_tree`:** In `runBinomial()`, the pairwise merging loop (`step = 1, 2, 4, ...`) always merges two trees of **equal rank and equal height** (for every power-of-two subtree). When ranks are equal, `ByRank` attaches `secondRoot` under `firstRoot` — the exact same direction as `Naive` (`parent[secondRoot] = firstRoot`). Thus both modes build an identical binomial tree topology of depth $\lfloor \log_2 n \rfloor$ (average depth $\approx \frac{1}{2}\log_2 n$), which is why `binomial_tree` specifically isolates the contribution of **Path Compression** (`8.1437` $\to$ `1.7787` hops/find at $n = 100{,}000$). Conversely, `adversarial_chain` and `kruskal_mixed_4n` break equal-rank symmetry and expose `Naive`'s $\Theta(n)$ collapse.
* **Direct verification of $O(\alpha(n))$:** On `kruskal_mixed_4n`, scaling $n$ by **100×** ($1{,}000 \to 100{,}000$) shifts `ByRank+PC` from `0.9345` to `0.9408` hops/find — virtually constant, matching Tarjan's bound where $\alpha(100{,}000) \le 4$.

---

## 4. Week 3 Optimization Experiment: $O(E)$ LSD Radix Sort for Kruskal

### 4.1. Hypothesis & Design (`src/Kruskal.cpp`)

Profiling showed that `std::sort` accounts for **83% to 99.88%** of Kruskal's total runtime on medium and dense graphs. Because `Edge::weight` is a 32-bit signed integer (`int`), we tested replacing comparison-based $O(E \log E)$ sorting with a **4-pass 8-bit LSD Radix Sort** (`Kruskal::sortEdgesRadix`, $O(4(E + 256)) = O(E)$):

1. **Signed integer support:** XORing each weight with `0x80000000u` flips bit 31 so negative values (`INT_MIN .. -1`) map to `0x00000000 .. 0x7FFFFFFF` and non-negative values (`0 .. INT_MAX`) map to `0x80000000 .. 0xFFFFFFFF`, preserving exact signed order.
2. **Byte-skip optimization:** When all $E$ edges share the same byte in a pass (e.g., upper 2 bytes for weights in `[-10000, 10000]`), the scatter pass is skipped after counting, cutting memory bandwidth in half.

### 4.2. Measured Before/After Data (`output/week3_mst_benchmark.csv`)

| Case | $E$ | `std::sort` (ms) | `LSD Radix` (ms) | Sort Speedup | Kruskal End-to-End (`std::sort` $\to$ `Radix`) |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `n1k_sparse` | 4,000 | 0.3641 | 0.2207 | **1.65×** | 0.44 ms $\to$ **0.28 ms** (1.57×) |
| `n1k_dense_80pct` | 400,000 | 68.7318 | 27.1968 | **2.53×** | 68.82 ms $\to$ **27.30 ms** (2.52×) |
| `n2k_adversarial_dense` | 1,999,000 | 212.8792 | 81.2265 | **2.62×** | 212.93 ms $\to$ **81.31 ms** (2.62×) |
| `n10k_sparse` | 40,000 | 4.8281 | 2.0552 | **2.35×** | 5.82 ms $\to$ **2.92 ms** (1.99×) |
| `n10k_dense` | 2,000,000 | 359.5952 | 147.3636 | **2.44×** | 360.76 ms $\to$ **148.67 ms** (2.43×) |
| `n100k_sparse` | 400,000 | 64.4515 | 26.2931 | **2.45×** | 77.40 ms $\to$ **40.71 ms** (1.90×) |
| `n100k_dense_capped` | 2,000,000 | 323.6541 | 125.8395 | **2.57×** | 336.16 ms $\to$ **138.85 ms** (2.42×) |

![Radix Sort vs std::sort](../output/week3_plots/radix_vs_stdsort.png)

### 4.3. Verdict: **KEPT (as opt-in `Kruskal::solveRadix()`)**

* **Impact on crossover:** On the $V = 2{,}000$ sweep, LSD Radix Sort shifts Kruskal's end-to-end crossover against Prim-Heap from **$d \approx 2\%$ up to $d \approx 50\%$** (`60.71 ms` vs `62.12 ms`), and makes Kruskal faster than Prim-Heap on `n10k_dense` (`148.67 ms` vs `162.76 ms`).
* **Trade-offs:** Requires an $O(E)$ auxiliary `std::vector<Edge>` buffer (`24 MB` for 2M edges) and sorts by `weight` only (no `(from, to)` secondary tie-breaker, though MST total weight is guaranteed identical). Therefore we preserve `Kruskal::solve()` (`std::sort`) as the deterministic default for legacy/CLI tests and provide `Kruskal::solveRadix()` for integer-weighted large graphs.

---

## 5. Real-World Application: Vietnam Inter-City Fiber Backbone Network

### 5.1. Problem Formulation & Datasets

A national telecom carrier plans a minimum-length high-capacity optical fiber backbone connecting **20 major Vietnamese cities** across Northern, Central, Central Highlands, and Southern corridors using **35 candidate road corridors** (approximate national-highway distances in kilometers, stored as pure integers in `examples/round2/vietnam_cities.txt` with human-readable names in `examples/round2/vietnam_cities_labels.txt`).

We also model an **archipelago extension** (`examples/round2/vietnam_cities_msf.txt`, **23 vertices, 36 corridors**) adding three island hubs — **Phú Quốc (20)**, **Thổ Chu (21)** linked by a `160 km` subsea cable, and isolated **Côn Đảo (22)** — to validate Minimum Spanning Forest (MSF) behavior on disconnected national infrastructure.

### 5.2. Cross-Solver Verification & Optimal 20-City Backbone (19 Edges, Total = `3,055 km`)

All four solvers (`Kruskal`, `Kruskal-Radix`, `Prim-Heap`, `Prim-Matrix`) return the exact same total backbone length **`3,055 km`** (`19` edges, `1` component), while inspecting different edge counts (`32` for Kruskal vs. `70` directed scans for Prim-Heap vs. `190` matrix entries for Prim-Matrix):

| # | Corridor Selected (Kruskal Order) | Length (km) | Region / Role |
| :---: | :--- | ---: | :--- |
| 1 | `1` Hải Phòng — `2` Hạ Long | 45 | Red River Delta / Northeast |
| 2 | `5` Ninh Bình — `6` Thanh Hóa | 65 | North Central gateway |
| 3 | `0` Hà Nội — `4` Thái Nguyên | 80 | Northern Midlands |
| 4 | `0` Hà Nội — `5` Ninh Bình | 95 | North–South spine |
| 5 | `8` Huế — `9` Đà Nẵng | 100 | Central Coast (Hải Vân corridor) |
| 6 | `15` TP. HCM — `16` Vũng Tàu | 100 | Southeast coastal hub |
| 7 | `0` Hà Nội — `1` Hải Phòng | 105 | Capital–Port link |
| 8 | `17` Cần Thơ — `18` Rạch Giá | 115 | Mekong Delta West |
| 9 | `18` Rạch Giá — `19` Cà Mau | 130 | Southernmost tip |
| 10 | `13` Nha Trang — `14` Đà Lạt | 135 | South Central–Highlands |
| 11 | `6` Thanh Hóa — `7` Vinh | 140 | North Central spine |
| 12 | `10` Quy Nhơn — `11` Pleiku | 165 | Central–Highlands link |
| 13 | `15` TP. HCM — `17` Cần Thơ | 170 | Southern–Mekong spine |
| 14 | `11` Pleiku — `12` Buôn Ma Thuột | 180 | Central Highlands spine |
| 15 | `12` Buôn Ma Thuột — `13` Nha Trang | 190 | Highlands–Coast link |
| 16 | `3` Lào Cai — `4` Thái Nguyên | 270 | Northwest spur |
| 17 | `9` Đà Nẵng — `10` Quy Nhơn | 300 | Central Coast spine |
| 18 | `14` Đà Lạt — `15` TP. HCM | 305 | Highlands–Southern spine |
| 19 | `7` Vinh — `8` Huế | 365 | Critical North–Central link |
| | **Total (19 edges, 1 component)** | **3,055 km** | **Verified by all 4 solvers** |

### 5.3. Resilience Sensitivity & Island MSF Analysis (`tests/round2_week3_test.cpp`)

* **Disruption 1 — Cut Vinh–Huế (`7–8`, 365 km):** Forces the North–Central cut to reroute via `7` Vinh — `11` Pleiku (`660 km`), increasing MST length from `3,055 km` to **`3,350 km`** (`+295 km`, `+9.66%`).
* **Disruption 2 — Cut Huế–Đà Nẵng (`8–9`, 100 km):** Forces rerouting via `8` Huế — `11` Pleiku (`415 km`), increasing MST length to **`3,370 km`** (`+315 km`, `+10.31%`).
* **Island MSF (`vietnam_cities_msf.txt`, 23 vertices, 36 edges):** All four solvers agree on **`3` components** (Mainland `3,055 km` + Phú Quốc–Thổ Chu `160 km` + isolated Côn Đảo `0 km`), **`20` edges** ($= 23 - 3$), and total weight **`3,215 km`**.

---

## 6. Formal Correctness Proof of Kruskal's Algorithm (Cut Property & Exchange Argument)

### 6.1. Preliminaries

Let $G = (V, E, w)$ be a connected, undirected, weighted graph with $w: E \to \mathbb{R}$.
* A **cut** $(S, V \setminus S)$ is a partition of $V$ into two non-empty disjoint subsets.
* An edge $e = (u, v) \in E$ **crosses** $(S, V \setminus S)$ if $|\{u, v\} \cap S| = 1$.
* An edge subset $A \subseteq E$ **respects** $(S, V \setminus S)$ if no edge in $A$ crosses $(S, V \setminus S)$.

### 6.2. Lemma (Cut Property — Proof by Exchange Argument)

**Statement:** Let $A \subseteq E$ be a subset of edges contained in some minimum spanning tree $T^*$ of $G$. Let $(S, V \setminus S)$ be any cut that $A$ respects, and let $e = (u, v)$ be a minimum-weight edge crossing $(S, V \setminus S)$. Then there exists a minimum spanning tree $T'$ of $G$ such that $A \cup \{e\} \subseteq T'$.

**Proof:**
1. If $e \in T^*$, set $T' = T^*$ and we are done ($A \cup \{e\} \subseteq T^*$).
2. Suppose $e \notin T^*$. Because $T^*$ is a spanning tree, there is a unique simple path $P$ connecting $u$ and $v$ in $T^*$. Adding $e$ to $T^*$ creates a unique cycle $C = P \cup \{e\}$.
3. Without loss of generality, let $u \in S$ and $v \in V \setminus S$. As path $P$ starts inside $S$ and ends outside $S$, $P$ must contain at least one edge $e' \neq e$ that crosses the cut $(S, V \setminus S)$.
4. Since $A$ respects $(S, V \setminus S)$ while $e'$ crosses it, we must have $e' \notin A$.
5. Form the exchanged graph $T' = (T^* \setminus \{e'\}) \cup \{e\}$:
   * *Cardinality:* $|T'| = |T^*| - 1 + 1 = |V| - 1$.
   * *Connectivity & Acyclicity:* Removing edge $e'$ from the unique cycle $C$ in $T^* \cup \{e\}$ breaks the cycle while keeping all vertices of $C$ mutually reachable, so $T'$ remains connected and acyclic — hence $T'$ is a spanning tree of $G$.
   * *Optimality:* Because $e$ has minimum weight among all edges crossing $(S, V \setminus S)$ and $e'$ also crosses this cut, $w(e) \le w(e')$. Therefore:
     $$w(T') = w(T^*) - w(e') + w(e) \le w(T^*).$$
     Since $T^*$ is a minimum spanning tree, $w(T^*) \le w(T')$, forcing $w(T') = w(T^*)$. Thus $T'$ is also a minimum spanning tree of $G$.
6. Since $A \subseteq T^*$ and $e' \notin A$, it follows that $A \cup \{e\} \subseteq T'$. $\blacksquare$

*(Corollary — Uniqueness: If all edge weights are pairwise distinct, then $w(e) < w(e')$ would yield $w(T') < w(T^*)$, contradicting the minimality of $T^*$; hence $e$ belongs to every MST, and the MST is unique.)*

### 6.3. Correctness of Kruskal's Algorithm via Loop Invariant

Kruskal's algorithm sorts edges in non-decreasing weight order $w(e_1) \le w(e_2) \le \dots \le w(e_m)$ and maintains a growing forest $A$, initially $\emptyset$.

* **Loop Invariant:** Immediately before examining edge $e_k$, there exists an MST $T^*$ of $G$ such that $A \subseteq T^*$.
* **Initialization ($k = 1$):** $A = \emptyset \subseteq T^*$ holds trivially for every MST $T^*$.
* **Maintenance:** Assume $A \subseteq T^*$ before step $k$, where $e_k = (u, v)$.
  * *Case 1 (`findRoot(u) == findRoot(v)`):* $u$ and $v$ are already connected in $(V, A)$, so adding $e_k$ creates a cycle. Kruskal skips $e_k$; $A$ is unchanged and the invariant holds.
  * *Case 2 (`findRoot(u) != findRoot(v)`):* Let $S \subset V$ be the vertex set of the connected component containing $u$ in $(V, A)$. Then $u \in S$, $v \in V \setminus S$, so $e_k$ crosses $(S, V \setminus S)$, and by definition of connected components, no edge of $A$ crosses $(S, V \setminus S)$ (so $A$ respects the cut). No earlier edge $e_j$ ($j < k$) can cross $(S, V \setminus S)$: if one existed, its endpoints would have been in distinct components when $e_j$ was processed, so Kruskal would already have added $e_j$ to $A$, contradicting that $A$ respects the cut. Therefore $e_k$ is a minimum-weight edge crossing $(S, V \setminus S)$. By the **Cut Property Lemma**, there exists an MST $T'$ containing $A \cup \{e_k\}$, preserving the invariant.
* **Termination:** When the loop ends (after selecting $|V| - 1$ edges or exhausting $E$), $(V, A)$ is a spanning tree of connected $G$ with $A \subseteq T^*$. Since $|A| = |T^*| = |V| - 1$, $A = T^*$ is an MST.
* **Extension to Disconnected Graphs (MSF):** Connected components $G_1, \dots, G_c$ share no vertices or edges. Applying the same invariant independently to each $G_i$ proves Kruskal selects $|V_i| - 1$ edges per component, yielding a Minimum Spanning Forest of size $\sum_{i=1}^c (|V_i| - 1) = |V| - c$.

---

## 7. False Starts, Bugs Encountered & Fixes

Recording our real dead ends and fixes from Week 3:

1. **92.1-Second Timeout on `Naive` Union-Find (`src/find_benchmark.cpp`):**
   * *What failed:* Our first `find_benchmark` draft ran `UnionMode::Naive` on `kruskal_mixed_4n` up to $n = 100{,}000$ for 6 trials (1 warm-up + 5 measured), causing the benchmark process to hang for over 9 minutes.
   * *Diagnosis:* An isolated single-run probe at $n = 100{,}000$ measured **`92,097.7 ms`** and **`7,111,058,761` hops** — even random unions degrade `Naive` linearly in tree height because attaching a giant tree under an isolated vertex occurs with probability ~50%.
   * *Fix:* Added `NAIVE_MIXED_MAX_N = 10000` with explicit CSV status `SKIPPED_QUADRATIC_TIME` and adjusted `adversarial_chain` query count to `1,000`, bringing full `DSA_find_benchmark` runtime down to `~4.0 s` while preserving all 3 workloads up to $n = 100{,}000$.
2. **Strict Parser Rejected `#` Comments in Vietnam Fixture (`examples/round2/vietnam_cities.txt`):**
   * *What failed:* Our initial fixture included `#` comment headers mapping city IDs to names. `GraphInput::read()` threw `V and E must be integers.` because it parses strict integer streams.
   * *Fix:* Kept `vietnam_cities.txt` and `vietnam_cities_msf.txt` strictly numeric (`V E` + `E` triples) and moved human-readable city names into `examples/round2/vietnam_cities_labels.txt`.
3. **False Checksum Failure Across `UnionMode` Policies (`src/find_benchmark.cpp`):**
   * *What failed:* Round 1's `find_benchmark.cpp` verified correctness by asserting equal `sum(findRoot(v) + 1)` across modes. When `Naive` and `ByRank` were added, they produced valid forests with different root vertex IDs, causing false mismatch exceptions.
   * *Fix:* Switched cross-mode verification to assert identical `finalComponents` across all 3 modes in `kruskal_mixed_4n` and `componentCount == 1` after building `adversarial_chain` and `binomial_tree`.
4. **Random Dense Graphs Masked Prim-Heap's Worst-Case $O(E \log V)$ (`src/benchmark.cpp`):**
   * *What failed:* In our first crossover sweep, `Prim-Heap` beat `Prim-Matrix` even at $90\%$ density ($V = 2{,}000$), appearing to contradict textbook $O(V^2)$ vs $O(E \log V)$ theory.
   * *Diagnosis & Fix:* Traced `src/Prim.cpp` line 117 (`weight < bestWeight[next]`) and identified the $O(V \ln V)$ expected-push property on uniform weights. Added `generateAdversarialPrimHeapDense(2000)` (`n2k_adversarial_dense`) + unit test `testAdversarialDenseCrossCheck()` in `tests/round2_week3_test.cpp`, proving `Prim-Matrix` (`16.07 ms` solve) beats `Prim-Heap` (`328.68 ms` solve) by **20.5×** under worst-case weights.

---

## 8. Individual Teach-Back & Worked Examples by Hand (Week 3 Focus)

### 8.1. Member 1 — Nguyễn Võ Đăng Trình (`25110067`)

* **Owned Modules in Week 3:** `Kruskal::sortEdgesRadix()` (`src/Kruskal.{h,cpp}`) and the MST scaling/adversarial/crossover harness (`src/benchmark.cpp`).

#### A. Worked Example by Hand #1 — Signed 32-Bit XOR Trick in `sortEdgesRadix()`
Consider 4 edge weights: `[-100, 0, 45, -1]`. Raw two's complement unsigned bytes would misorder `-1` (`0xFFFFFFFF`) after `45` (`0x0000002D`). Flipping bit 31 via `key = uint32_t(w) ^ 0x80000000u`:

| Original `int32` Weight | Two's Complement Hex | `key = w ^ 0x80000000u` | Byte 3 (MSB) | Byte 2 | Byte 1 | Byte 0 (LSB) | Sorted Order |
| ---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `-100` | `0xFFFFFF9C` | `0x7FFFFF9C` | `0x7F` | `0xFF` | `0xFF` | `0x9C` | **1st** |
| `-1` | `0xFFFFFFFF` | `0x7FFFFFFF` | `0x7F` | `0xFF` | `0xFF` | `0xFF` | **2nd** |
| `0` | `0x00000000` | `0x80000000` | `0x80` | `0x00` | `0x00` | `0x00` | **3rd** |
| `45` | `0x0000002D` | `0x8000002D` | `0x80` | `0x00` | `0x00` | `0x2D` | **4th** |

* **Pass 0 (`shift=0`, Byte 0):** Orders buckets `0x00 (0) < 0x2D (45) < 0x9C (-100) < 0xFF (-1)`.
* **Pass 1 (`shift=8`, Byte 1):** Stable partition puts `0x00` (`0, 45`) before `0xFF` (`-100, -1`).
* **Pass 2 (`shift=16`, Byte 2):** Same split (`0x00` vs `0xFF`), preserving relative order within each group.
* **Pass 3 (`shift=24`, Byte 3):** Places `0x7F` (`-100, -1`) ahead of `0x80` (`0, 45`) $\implies$ final order **`[-100, -1, 0, 45]`**.

#### B. Worked Example by Hand #2 — Adversarial Dense $K_4$ Forcing Every Edge Into `Prim-Heap`
Using `generateAdversarialPrimHeapDense(4)`: spine edges `(0,1)=1, (1,2)=1, (2,3)=1`; non-spine edges `(0,2)=14, (0,3)=14, (1,3)=13`.

| Step | Popped Vertex | Unvisited Neighbors Inspected | `weight < bestWeight[next]`? | Heap Pushes This Step |
| :---: | :---: | :--- | :--- | :---: |
| 0 | `0` (`w=0`) | `(0,1)=1`, `(0,2)=14`, `(0,3)=14` | All `< LLONG_MAX` $\implies$ **3 pushes** | 3 |
| 1 | `1` (`w=1`) | `(1,2)=1 < 14`, `(1,3)=13 < 14` | Both strictly smaller $\implies$ **2 pushes** | 2 |
| 2 | `2` (`w=1`) | `(2,3)=1 < 13` | Strictly smaller $\implies$ **1 push** | 1 |
| 3 | `3` (`w=1`) | None unvisited | Remaining stale entries popped & skipped | 0 |

Total pushes = $3 + 2 + 1 = 6 = E = \binom{4}{2}$. Scaling this exact pattern to $V = 2{,}000$ forces all $1{,}999{,}000$ edges into the heap, explaining why `Prim-Heap` jumped to `328.68 ms` while `Prim-Matrix` stayed at `16.07 ms`.

#### C. Edge Cases Verified (Member 1)

| Edge Case | Expected Behavior | Observed Result |
| :--- | :--- | :--- |
| Empty graph ($E = 0$) & single negative edge (`-42`) | No out-of-bounds buffer access; sorted | **PASS** |
| Extreme signed 32-bit weights (`INT_MIN`, `-100000`, `-1`, `0`, `1`, `INT_MAX`) | `INT_MIN` first, `INT_MAX` last, non-decreasing | **PASS** |
| All equal weights (`777`) | All 4 radix passes trigger byte-skip (`counts == n`); valid MST | **PASS** |
| Adversarial complete graph $K_{40}$ & $K_{2000}$ | All 4 solvers return exact MST weight $V - 1$ (`39` and `1999`) | **PASS** |
| $V = 100{,}000$ in `DSA_benchmark` | Prim-Matrix skipped cleanly (`SKIPPED_OOM_LIMIT`) instead of 80 GB OOM | **PASS** |

---

### 8.2. Member 2 — Trần Hải Nam (`25110045`)

* **Owned Modules in Week 3:** `src/find_benchmark.cpp`, Vietnam city datasets (`examples/round2/vietnam_cities*.txt`), `tests/round2_week3_test.cpp`, and `scripts/plot_week3.py`.

#### A. Worked Example by Hand #1 — Cut Property & Exchange on the Vietnam 20-City Network
After Kruskal selects its first 18 edges on `vietnam_cities.txt` (total weight `2,690 km`), two connected components remain:
* **Northern Cluster $S$:** `{0 Ha_Noi, 1 Hai_Phong, 2 Ha_Long, 3 Lao_Cai, 4 Thai_Nguyen, 5 Ninh_Binh, 6 Thanh_Hoa, 7 Vinh}` ($|S| = 8$).
* **Central + Southern Cluster $V \setminus S$:** `{8 Hue, 9 Da_Nang, ..., 19 Ca_Mau}` ($|V \setminus S| = 12$).

Scanning all 35 edges of `vietnam_cities.txt`, **exactly two edges** cross the cut $(S, V \setminus S)$:
1. `7` Vinh — `8` Huế (`365 km`) $\leftarrow$ **minimum crossing edge** (selected by Cut Property $\implies$ MST = `2,690 + 365 = 3,055 km`).
2. `7` Vinh — `11` Pleiku (`660 km`).

If a fiber break destroys `7` Vinh — `8` Huế (`365 km`), the only remaining crossing edge is `7` Vinh — `11` Pleiku (`660 km`). By the Exchange Argument, the new MST weight must be exactly `3,055 - 365 + 660 = 3,350 km` — confirmed verbatim by `testVietnamConnected()` across Kruskal and Prim-Heap!

#### B. Worked Example by Hand #2 — `Naive` vs. `ByRank` vs. `ByRank+PC` on a 4-Node Chain
Sequence: `unite(1,0)`, `unite(2,1)`, `unite(3,2)`, then `findRoot(0)` twice:

| Mode | Parent Array After 3 Unions (`[0,1,2,3]`) | Hops on 1st `findRoot(0)` | Parent Array After 1st `findRoot(0)` | Hops on 2nd `findRoot(0)` |
| :--- | :---: | :---: | :---: | :---: |
| **`Naive`** (`parent[r2]=r1`) | `[1, 2, 3, 3]` (chain height 3) | **3** (`0→1→2→3`) | `[1, 2, 3, 3]` (unchanged) | **3** |
| **`ByRank`** (no PC) | `[1, 1, 1, 1]` (star height 1, `rank[1]=1`) | **1** (`0→1`) | `[1, 1, 1, 1]` | **1** |
| **`ByRank+PC`** | `[1, 1, 1, 1]` | **1** (`0→1`) | `[1, 1, 1, 1]` | **1** |

When scaled to $n = 100{,}000$, `Naive`'s chain reaches height `99,999` (average `50,079` hops/find), whereas `ByRank` keeps height `1` (`1.0000` hop/find).

#### C. Edge Cases Verified (Member 2)

| Edge Case | Expected Behavior | Observed Result |
| :--- | :--- | :--- |
| Vietnam 20-city connected backbone (`vietnam_cities.txt`) | 19 edges, 1 component, `3,055 km` across all 4 solvers | **PASS** |
| Corridor disruptions (`7–8` Vinh–Huế & `8–9` Huế–Đà Nẵng) | Valid rerouted MST: `3,350 km` (`+295`) and `3,370 km` (`+315`) | **PASS** |
| Disconnected archipelago (`vietnam_cities_msf.txt`, 23 vertices) | 3 components, 20 edges, `3,215 km` across all 4 solvers | **PASS** |
| `Naive` vs `ByRank` vs `ByRank+PC` on `adversarial_chain` ($n=100{,}000$) | `50,079` hops/find vs `1.00` hop/find, `1` component | **PASS** |

---

## 9. Build Instructions, Automated Tests & Verbatim Verification Log

### 9.1. Reproducible Commands

```bash
# 1. Configure and build all targets in Release mode
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# 2. Run all 6 automated CTest suites
ctest --test-dir build --output-on-failure

# 3. Reproduce Week 3 MST scaling + adversarial + crossover CSVs (median of 5 trials)
./build/DSA_benchmark --mst output/week3_mst_benchmark.csv --crossover output/week3_crossover.csv --repeats 5

# 4. Reproduce Tarjan Union-Find hop benchmark CSV
./build/DSA_find_benchmark output/week3_find_benchmark.csv --repeats 5

# 5. Verify Vietnam 20-city backbone across all 3 CLI algorithms
./build/DSA --algo kruskal < examples/round2/vietnam_cities.txt
./build/DSA --algo prim-heap < examples/round2/vietnam_cities.txt
./build/DSA --algo prim-matrix < examples/round2/vietnam_cities.txt

# 6. Regenerate all 5 PNG plots from CSVs
python3 scripts/plot_week3.py
```

### 9.2. Automated Test Suite Summary (6/6 Suites PASS)

| # | CTest Suite | Binary | Result |
| :---: | :--- | :--- | :--- |
| 1 | `Week1Core` | `DSA_tests` | **PASS** (`8/8 checks`) |
| 2 | `Week2Validation` | `DSA_week2_tests` | **PASS** (`2,787 checks`, 250 random graphs) |
| 3 | `Week3Generator` | `DSA_week3_tests` | **PASS** (`45 scenarios`) |
| 4 | `BruteForceMST` | `DSA_brute_force_tests` | **PASS** (`3 fixtures + 100 random graphs`, Kruskal + PrimHeap + PrimMatrix) |
| 5 | `Round2Week2PrimAndDSU` | `DSA_round2_week2_tests` | **PASS** (`11,350 checks` on macOS `clang++`/`libc++`; `11,335 checks` on Linux `g++`/`libstdc++` due to `std::uniform_int_distribution` variance) |
| 6 | `Round2Week3VietnamAndRadix` | `DSA_round2_week3_tests` | **PASS** (`976 checks`, Vietnam MST/MSF, disruptions, Radix `INT_MIN..INT_MAX`, adversarial $K_{40}$) |

### 9.3. Verbatim Test & CLI Output Log (Verified on macOS `clang++ -std=c++11 -O2 -Wall -Wextra -Werror`)

```text
RESULT: 8/8 checks passed.
PASS: 2787 checks (250 random graphs, both compression modes).
PASS: 45 generator scenarios, round trips, sorted pass and boundary cases.
PASS: 3 fixed fixtures (6..8 vertices) and 100 random graphs (Kruskal off/on, PrimHeap, PrimMatrix).
PASS: Round 2 Week 2 test suite (11350 checks across DSU modes, 5 fixtures, edge cases, and 60 random graphs).
All Round 2 Week 3 tests PASSED (976 checks).

$ ./build/DSA --algo kruskal < examples/round2/vietnam_cities.txt
Selected edges: 19 | Edges examined: 32 | Total weight: 3055 | Components: 1

$ ./build/DSA --algo prim-heap < examples/round2/vietnam_cities.txt
Algorithm: prim-heap
Selected edges: 19 | Edges examined: 70 | Total weight: 3055 | Components: 1

$ ./build/DSA --algo prim-matrix < examples/round2/vietnam_cities.txt
Algorithm: prim-matrix
Selected edges: 19 | Edges examined: 190 | Total weight: 3055 | Components: 1
```

---

## 10. Week 3 Syllabus Linkage (Appendix A — Project #21)

| Syllabus Topic | Concept Demonstrated in Week 3 | Code / Report Artifact |
| :--- | :--- | :--- |
| **Graphs (MST / MSF)** | Cut Property & Exchange Argument proof; Kruskal vs. Prim-Heap vs. Prim-Matrix density crossover & adversarial dense test; Vietnam fiber backbone & disruption sensitivity | Sections 2, 5, 6; `src/benchmark.cpp`, `examples/round2/vietnam_cities*.txt` |
| **Greedy Algorithms** | Loop invariant establishing greedy choice optimality at every Kruskal step and MSF generalization | Section 6.2–6.3 |
| **Disjoint Sets (Union-Find)** | Experimental separation of `Naive` ($\Theta(n)$), `ByRank` ($\Theta(\log n)$), and `ByRank+PC` ($O(\alpha(n))$) via exact `totalFindHops` | Section 3; `src/find_benchmark.cpp`, `output/week3_find_benchmark.csv` |
| **Sorting (L3–L4 & Non-Comparison)** | Overcoming Kruskal's $\Omega(E \log E)$ comparison sort bottleneck using $O(E)$ LSD Radix Sort on 32-bit signed keys | Section 4; `Kruskal::sortEdgesRadix()` in `src/Kruskal.cpp` |
| **Complexity Analysis (L2)** | Reconciling worst-case vs. expected-case complexity (Prim-Heap lazy-push $O(V \ln V)$ on random dense vs $\Theta(E)$ on adversarial dense) and memory bounds (80 GB OOM at $n = 100{,}000$) | Section 2.4 |

---

## 11. Individual AI Log — Week 3

### 11.1. Member 1 — Nguyễn Võ Đăng Trình (`25110067`)

| # | Tool & Date | Prompt Summary | AI Output Summary | Verification Method | AI Error / Weakness & Student Modification |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 | Gemini (`2026-12-25`) | Asked how to design a Week 3 benchmark harness comparing Kruskal, Prim-Heap, and Prim-Matrix across $n = 1k, 10k, 100k$ without crashing on RAM, and what optimization best fits Kruskal's sorting bottleneck. | Suggested guarding `Prim-Matrix` at $n = 100{,}000$ (`SKIPPED_OOM_LIMIT`), sweeping density at $n = 2{,}000 / 5{,}000$ for crossover detection, and testing an $O(E)$ 4-pass 8-bit LSD Radix Sort with `^ 0x80000000u` sign-bit flipping. | Compiled `Kruskal.cpp` and `benchmark.cpp` with `-std=c++11 -O2 -Wall -Wextra -Werror`, ran `Round2Week3VietnamAndRadix` (`976` checks including `INT_MIN..INT_MAX`), and ran `DSA_benchmark` across all 24 cases. | Initial draft set `--dense-cap 5000000` which stressed memory and lengthened runs; I tuned default `--dense-cap` to `2000000` (keeping it CLI-configurable up to `20M`), verified cross-solver equality on every trial, and added a byte-skip check for equal-weight inputs. |
| 2 | Gemini (`2026-12-25`) | Asked why `Prim-Heap` (`24.11 ms`) beat `Prim-Matrix` (`34.62 ms`) even at $90\%$ density ($V = 2{,}000$), and how to construct an adversarial dense graph to trigger `Prim-Heap`'s worst-case $O(E \log V)$. | Explained the $O(V \ln V)$ expected lazy-push filtering on uniform weights and suggested a complete graph with spine weight `1` and strictly decreasing non-spine weights $(V - i) + 10$. | Implemented `generateAdversarialPrimHeapDense(2000)` in `src/benchmark.cpp` and `testAdversarialDenseCrossCheck()` on $K_{40}$; hand-traced $K_4$ to confirm $E = 6$ pushes; timed $K_{2000}$ (`Prim-Matrix` `16.07 ms` vs `Prim-Heap` `328.68 ms`). | AI's initial benchmark suite only tested uniform random graphs, which hid `Prim-Heap`'s worst-case collapse; I added `n2k_adversarial_dense` directly into `DSA_benchmark`, added an automated $K_{40}$ correctness test, and plotted the contrast in `adversarial_vs_random_dense.png`. |

### 11.2. Member 2 — Trần Hải Nam (`25110045`)

| # | Tool & Date | Prompt Summary | AI Output Summary | Verification Method | AI Error / Weakness & Student Modification |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 | Gemini (`2026-12-25`) | Asked how to structure `src/find_benchmark.cpp` to separate `Naive`, `ByRank`, and `ByRank+PC` via `totalFindHops` and verify Tarjan's $O(\alpha(n))$ bound cleanly. | Proposed three workloads (`adversarial_chain`, `binomial_tree`, `kruskal_mixed_4n`) across $n = 1{,}000 \dots 100{,}000$ and CSV output for plotting. | Compiled and ran `DSA_find_benchmark` (`~4.0 s`), verified `output/week3_find_benchmark.csv`, and hand-traced a 4-node chain to confirm `totalFindHops` counts. | **Two concrete catches:** (1) Initial draft ran `Naive` on `kruskal_mixed_4n` at $n = 100{,}000$ for 6 trials, timing out (>9 min; single probe = `92.1 s`, `7.11B` hops) — I added `NAIVE_MIXED_MAX_N = 10000` with `SKIPPED_QUADRATIC_TIME`; (2) Replaced Round 1's root-ID checksum with `finalComponents` equality since `Naive` and `ByRank` pick different root IDs, and documented why `Naive == ByRank` on `binomial_tree`. |
| 2 | Gemini (`2026-12-25`) | Asked for a realistic 20-city Vietnam backbone graph + island MSF scenario compatible with `GraphInput::read()` and a formal Cut Property / Exchange Argument outline for `WEEK3_REPORT.md`. | Drafted a 20-city/35-corridor road-distance graph, a 23-vertex island MSF extension, and a proof outline for Cut Property and Kruskal's loop invariant. | Ran `DSA_round2_week3_tests` (`976` checks) and CLI runs (`kruskal`, `prim-heap`, `prim-matrix`) on `vietnam_cities.txt`; hand-traced the North–Central cut (`7–8` Vinh–Huế vs `7–11` Pleiku) to verify `3,055 -> 3,350 km`. | Initial Vietnam fixture included `#` comment headers, which our strict integer parser `GraphInput::read()` rejected. I stripped comments from `.txt` graph inputs, created `vietnam_cities_labels.txt` for city names, and added two fiber-cut disruption assertions (`3,350 km` and `3,370 km`) to `tests/round2_week3_test.cpp`. |

---

## 12. Plan for Week 4 (Finalize, Reflect & Defense Preparation)

1. Consolidate the final report (`FINAL_REPORT.md`) with final complexity tables, limitations, and requirement-to-code mapping.
2. Prepare the 10 expected oral-defense Q&A items (covering `GRAPH` and `SORT` families from Appendix B: hand trace, Cut Property, Tarjan hops, live modification drills such as Maximum Spanning Tree or cycle reporting).
3. Finalize individual reflections ("what was hardest" and "what I would change with 2 more weeks") and tag `week4` / `final`.
