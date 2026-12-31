# Final Technical Report: Minimum Spanning Tree with Union-Find (Kruskal's Algorithm)

* **Course:** Data Structures and Algorithms (`DASA240179E_01FIE`)
* **Instructor:** Huỳnh Xuân Phụng
* **Project (#21):** Minimum Spanning Tree with Union-Find (Kruskal's Algorithm) — Final Round
* **Team Members (Round 2):**
  * Member 1: Nguyễn Võ Đăng Trình — Student ID: `25110067`
  * Member 2: Trần Hải Nam — Student ID: `25110045`
* **Submission Date:** `2026-12-30`
* **Repository:** https://github.com/HaiNamTran112/DSAKruskal
* **Release Tags:** `week2` (`6e5007c`), `week3` (`1eac126`), `week4`

---

## 1. Executive Summary & Project Evolution (Weeks 1–4)

This project implements, proves, optimizes, and benchmarks **Minimum Spanning Tree (MST) and Minimum Spanning Forest (MSF)** algorithms centered on **Kruskal's algorithm with Disjoint-Set Union (Union-Find)**, evaluated against two variants of **Prim's algorithm** (Binary Min-Heap + Adjacency List, and Adjacency Matrix). Building transparently upon our Round 1 baseline, we executed four incremental engineering milestones:

* **Week 1 (Audit, Hand Traces & Plan — `557f46f`):** Audited the Round 1 codebase and identified four concrete defects: `UnionFind` lacked Union by Rank (`rank[]`), `Kruskal::solveSorted()` included `validate()` and `is_sorted()` inside timed benchmark passes, `GraphInput::MAX_EDGES` was capped at `2M`, and `GraphGenerator` used memory-heavy `std::set<std::pair<int,int>>`. Each member manually traced a 6-vertex, 9-edge graph (`hand_trace_6v.txt`, `hand_trace_6v_m2.txt`) with Mermaid tree snapshots.
* **Week 2 (Core Implementation & Cross-Validation — tag `week2` / `6e5007c`):** Resolved all audit findings (`b22657c`, `d8a19fe`, `7e56fdc`), implemented `Prim::solveHeap()` and `Prim::solveMatrix()` with full MSF support and `--algo` CLI flags (`b292910`), and verified correctness across 5 CTest suites (`2945ee5`), including an exhaustive brute-force spanning-tree oracle.
* **Week 3 (Benchmarks, Optimization, Real-World Modeling & Proof — tag `week3` / `1eac126`):** Implemented an opt-in $O(E)$ **4-pass 8-bit LSD Radix Sort** (`1edb851`), built a median-of-5 MST scaling, crossover, and adversarial dense $K_{2000}$ benchmark harness (`89d4c13`), verified Tarjan's $O(\alpha(n))$ bound via exact `totalFindHops` (`6d2bbc6`), modeled a 20-city Vietnam optical fiber backbone + 23-vertex island MSF extension (`49ed10a`), and proved Kruskal's correctness via the Cut Property and Exchange Argument.
* **Week 4 (Finalization, Reflection & Defense Readiness — tag `week4`):** Polished `README.md`, synthesized all theoretical derivations and experimental findings into this Final Report, mapped every requirement to exact `file:line` locations, unified our 4-week AI audit trail, and prepared 10 oral-defense Q&A scenarios.

---

## 2. System Architecture & Key Data Structures

| Module | File(s) | Core Representation & Invariants |
| :--- | :--- | :--- |
| **Graph & Result Models** | `src/Edge.h`, `src/Graph.h`, `src/MSTResult.h` | Edge list `std::vector<Edge>` (`int from, to, weight`); `MSTResult` records selected edges, `long long totalWeight` (prevents 32-bit overflow), `componentCount`, `hasSpanningTree`, and `edgesExamined`. |
| **Disjoint-Set Union** | `src/UnionFind.{h,cpp}` | Flat integer arrays `parent[]`, `rank[]`, `setSize[]` ($12V$ bytes). Supports `UnionMode::ByRank`, `BySize`, and `Naive`; two-pass iterative Path Compression (no recursion stack overflow); exact `totalFindHops` counter. |
| **Kruskal Solver** | `src/Kruskal.{h,cpp}` | `solve()` sorts via `std::sort` on `(weight, from, to)`; `solveRadix()` sorts via 4-pass 8-bit LSD Radix Sort (`weight ^ 0x80000000u` + byte-skip); `solveSortedUnchecked()` isolates the Union-Find pass for benchmarking; terminates early at `V - 1` edges. |
| **Prim Solvers (MSF)** | `src/Prim.{h,cpp}` | `solveHeap()` builds `AdjacencyList` and runs a lazy-push `std::priority_queue` wrapped in an outer loop over all unvisited vertices for MSF; `solveMatrix()` builds a flat `V x V` `long long` table (`LLONG_MAX` sentinel, `MAX_MATRIX_VERTICES = 15000`) and runs $O(V^2)$ linear minimum selection. |
| **Input & Generator** | `src/GraphInput.{h,cpp}`, `src/GraphGenerator.{h,cpp}` | Strict integer stream validation (`MAX_VERTICES = 1,000,000`, `MAX_EDGES = 20,000,000`); deterministic `std::mt19937` generator deduplicating undirected edges via packed 64-bit keys `(a << 32) | b` in `std::unordered_set<uint64_t>`. |
| **Benchmarks & Tests** | `src/benchmark.cpp`, `src/find_benchmark.cpp`, `tests/*.cpp` | Warm-up + median of 5 trials, separated build/sort/solve timers, cross-solver equality assertions, and 6 CTest suites covering unit, boundary, randomized, brute-force, Vietnam backbone, and adversarial cases. |

---

## 3. Formal Correctness & Derived Complexity Analysis

### 3.1. Correctness Summary (Cut Property, Exchange Argument & Loop Invariants)

* **Cut Property Lemma (Exchange Argument):** If edge subset $A \subseteq T^*$ (for some MST $T^*$) respects a cut $(S, V \setminus S)$, and $e = (u, v)$ is a minimum-weight edge crossing $(S, V \setminus S)$, then either $e \in T^*$ or adding $e$ to $T^*$ creates a unique cycle containing another crossing edge $e' \notin A$ with $w(e) \le w(e')$. Exchanging $T' = (T^* \setminus \{e'\}) \cup \{e\}$ preserves $|V| - 1$ edges, connectivity, acyclicity, and satisfies $w(T') = w(T^*) - w(e') + w(e) \le w(T^*)$, so $T'$ is an MST containing $A \cup \{e\}$.
* **Kruskal Loop Invariant (`src/Kruskal.cpp:119–131`):** Before examining edge $e_k$ in non-decreasing weight order, there exists an MST $T^*$ containing the current acyclic forest $A$. Whenever `groups.unite(edge.from, edge.to)` succeeds, $e_k$ is guaranteed to be a minimum-weight edge crossing the cut induced by `edge.from`'s component in $(V, A)$; by the Cut Property, $A \cup \{e_k\}$ stays extendable to an MST. On disconnected graphs, applying the invariant independently per connected component proves Kruskal outputs a Minimum Spanning Forest of $|V| - c$ edges.
* **Prim Loop Invariant (`src/Prim.cpp:89–124` & `146–176`):** At every iteration inside a component, the visited vertex set $S$ and selected edges $A$ form a subtree of some MST of that component, and `bestWeight[v]` (or `minWeight[v]`) equals $\min\{w(u, v) : u \in S,\ (u, v) \in E\}$. Selecting the unvisited vertex $v^*$ minimizing that value adds a lightest edge crossing $(S, V \setminus S)$, preserving optimality by the Cut Property.

### 3.2. First-Principles Complexity Derivation (Reconciled with Measurements)

1. **Union-Find Operations (`src/UnionFind.cpp`):**
   * *Naive (`UnionMode::Naive`, no PC):* Attaching `secondRoot` under `firstRoot` allows a chain of length $V - 1$, giving worst-case $O(V)$ per `findRoot()`. Measured on `adversarial_chain` ($V = 100{,}000$): **`50,079.42` hops/find** ($\approx V / 2$).
   * *Union by Rank only (`ByRank`, no PC):* By induction on rank $r$, every root of rank $r$ has at least $2^r$ descendants (since rank increases by 1 only when two trees of equal rank $r$ merge, giving $\ge 2^r + 2^r = 2^{r+1}$ nodes). Thus $r \le \lfloor \log_2 V \rfloor$, bounding every `findRoot()` to $O(\log V)$. Measured on `binomial_tree` ($V = 100{,}000$): **`8.1437` hops/find** ($\approx \frac{1}{2}\log_2 100{,}000 = 8.30$).
   * *Union by Rank + Path Compression (`ByRank+PC`):* By Tarjan's amortized analysis (1975), any sequence of $m$ `unite`/`findRoot` operations on $V$ elements takes $O(m \cdot \alpha(V))$ time, where $\alpha(V) \le 4$ for all $V \le 2^{65536}$. Measured on `kruskal_mixed_4n`: **`0.9345` hops/find** at $V = 1{,}000$ vs. **`0.9408` hops/find** at $V = 100{,}000$ (+0.7% across a 100× scale jump).
2. **Kruskal (`std::sort` vs. `LSD Radix Sort`):**
   * *Standard (`Kruskal::solve`):* Sorting $E$ edges takes $O(E \log E)$; up to $E$ `unite()` calls take $O(E \cdot \alpha(V))$; total time is **$O(E \log E)$** (equivalently $O(E \log V)$ on simple graphs since $E \le V^2$), space is **$O(V + E)$**. In practice, sorting consumes **83%–99.88%** of total runtime.
   * *LSD Radix Sort (`Kruskal::solveRadix`):* Four fixed 8-bit passes each perform one counting scan ($O(E)$), one prefix-sum over $B = 256$ buckets ($O(B)$), and one scatter write ($O(E)$). Total sort time is **$O(4(E + 256)) = O(E)$**, reducing overall Kruskal time to **$O(E \cdot \alpha(V))$** at the cost of an extra $O(E)$ `Edge` buffer (`12E` bytes).
3. **Prim's Algorithm (Heap vs. Matrix):**
   * *Binary Min-Heap (`Prim::solveHeap`):* Building adjacency lists takes $O(V + E)$. Each vertex is settled once ($V$ iterations) and each edge is scanned twice ($2E$ relaxations). In the **worst case**, every relaxation decreases `bestWeight[next]` and pushes onto `std::priority_queue`, yielding **$O((V + E) \log E) = O((V + E) \log V)$** time and **$O(V + E)$** space. On **uniform random weights**, however, the $k$-th edge into an unvisited vertex sets a new minimum with probability $1/k$, so expected heap pushes drop to $O(V \ln V)$ and expected runtime becomes **$O(E + V \log^2 V)$**.
   * *Adjacency Matrix (`Prim::solveMatrix`):* Building the matrix takes $O(V^2 + E)$ and allocates $8V^2$ bytes (`long long`). Each of $V$ outer steps performs one $O(V)$ linear scan to choose the next vertex and one $O(V)$ row relaxation scan, giving strict **$\Theta(V^2)$** time and **$\Theta(V^2)$** space independent of $E$.

### 3.3. Consolidated Complexity & Empirical Summary Table

| Algorithm | Time (Worst-Case) | Time (Expected Random) | Auxiliary Space | Best Regime (Verified Empirically) |
| :--- | :--- | :--- | :--- | :--- |
| **Kruskal (`std::sort` + ByRank+PC)** | $O(E \log E)$ | $O(E \log E)$ | $O(V + E)$ | Sparse graphs ($\bar{d} \lesssim 25\text{–}40$); edge-list inputs |
| **Kruskal (`LSD Radix` + ByRank+PC)** | $O(E \cdot \alpha(V))$ (32-bit int) | $O(E \cdot \alpha(V))$ | $O(V + 2E)$ | Sparse & medium-dense integer graphs (shifts crossover at $V=2k$ from ~2% to ~50%) |
| **Prim (`Binary Heap` + Adj List)** | $O((V + E) \log V)$ | $O(E + V \log^2 V)$ | $O(V + E)$ | Random medium-to-dense graphs; large $V$ ($100k$) where matrix OOMs |
| **Prim (`Adjacency Matrix`)** | $\Theta(V^2)$ | $\Theta(V^2)$ | $\Theta(V^2)$ | Very dense graphs with $V \le 15{,}000$, especially adversarial decreasing weights (`20.5×` faster than Prim-Heap on $K_{2000}$) |

---

## 4. Synthesis of Experimental Results & Real-World Case Study

### 4.1. Key Quantitative Findings (Reproduced & Verified at Tag `week3`)

1. **Scaling & Crossover (`output/week3_mst_benchmark.csv`, `output/week3_crossover.csv`):**
   * On sparse graphs ($E = 4V$), Kruskal (`std::sort`) consistently beats Prim-Heap end-to-end: `0.44 ms` vs `0.62 ms` ($V=1k$), `5.82 ms` vs `8.43 ms` ($V=10k$), and `77.40 ms` vs `254.05 ms` ($V=100k$).
   * The end-to-end crossover between Kruskal (`std::sort`) and Prim-Heap occurs at average degree **$\bar{d} \approx 25\text{–}40$** ($d \approx 1.8\%\text{–}2.0\%$ at $V=2{,}000$; $d \approx 0.45\%\text{–}0.50\%$ at $V=5{,}000$).
   * **Expected vs. Worst-Case Dense Contrast:** On uniform random $V = 2{,}000,\ d = 90\%$ ($E = 1.80\text{M}$), Prim-Heap core (`24.11 ms`) outperformed Prim-Matrix core (`34.62 ms`) due to lazy-push filtering. On our adversarial complete graph `n2k_adversarial_dense` ($K_{2000},\ E = 1{,}999{,}000$), Prim-Heap core degraded **13.6×** to **`328.68 ms`**, while Prim-Matrix core ran in **`16.07 ms`** (**20.5× faster**), confirming worst-case theory.
2. **LSD Radix Sort Optimization (`src/Kruskal.cpp`):**
   * Achieved **1.65× to 2.62×** sorting speedup across all 7 main cases (e.g., `n10k_dense`: `360.76 ms` $\to$ `148.67 ms`; `n100k_dense_capped`: `336.16 ms` $\to$ `138.85 ms`), pushing the Kruskal vs. Prim-Heap crossover at $V = 2{,}000$ from **~2% to ~50%**. Kept as opt-in `Kruskal::solveRadix()`.
3. **Tarjan $O(\alpha(n))$ Verification (`output/week3_find_benchmark.csv`):**
   * `adversarial_chain` ($V=100k$): `Naive` = **`50,079.42`** hops/find vs. `ByRank` / `ByRank+PC` = **`1.0000`** hop/find.
   * `binomial_tree` ($V=100k$): `Naive` = `ByRank` = **`8.1437`** hops/find ($\approx \frac{1}{2}\log_2 n$) vs. `ByRank+PC` = **`1.7787`** hops/find.
   * `kruskal_mixed_4n` ($V=1k \to 100k$): `ByRank+PC` stays flat at **`0.9345` $\to$ `0.9408`** hops/find while `Naive` collapses quadratically (`928.82` hops/find at $V=10k$; `92.1 s` / `7.11B` hops in a single probe at $V=100k$).
4. **Vietnam Inter-City Fiber Backbone (`examples/round2/vietnam_cities*.txt`):**
   * 20 cities, 35 corridors: all 4 solvers return exact MST **`3,055 km`** (`19` edges, `1` component).
   * Single-link disruptions verified by Exchange Argument & unit tests: cutting `7` Vinh–`8` Huế (`365 km`) reroutes via `7` Vinh–`11` Pleiku (`660 km`) $\implies$ **`3,350 km`** (`+295 km`); cutting `8` Huế–`9` Đà Nẵng (`100 km`) reroutes via `8` Huế–`11` Pleiku (`415 km`) $\implies$ **`3,370 km`** (`+315 km`).
   * 23-vertex island extension (adding Phú Quốc–Thổ Chu `160 km` and isolated Côn Đảo): all 4 solvers return MSF **`3,215 km`**, **`20` edges**, **`3` components**.

![Crossover Sweep V=2000](../output/week3_plots/crossover_n2000.png)

![Adversarial vs Random Dense](../output/week3_plots/adversarial_vs_random_dense.png)

![Tarjan Union-Find Verification](../output/week3_plots/find_hops_tarjan.png)

![LSD Radix Sort Speedup](../output/week3_plots/radix_vs_stdsort.png)

---

## 5. Known Limitations & Engineering Trade-Offs

1. **Adjacency Matrix Memory Wall (`Prim::MAX_MATRIX_VERTICES = 15000`):** Storing `long long` weights requires $8V^2$ bytes (`1.8 GB` at $V = 15{,}000$; `80 GB` at $V = 100{,}000$). Consequently, `Prim::solveMatrix()` cannot scale to $V = 100{,}000$ on consumer hardware and explicitly throws `std::invalid_argument` above `15,000` vertices.
2. **Lazy-Push Heap Duplication in `Prim::solveHeap()`:** Because `std::priority_queue` has no `decrease-key` operation, stale `(weight, to, from)` entries remain in the heap until popped and discarded (`if (visited[current.to]) continue;`). Worst-case heap memory grows to $O(E)$ instead of $O(V)$, and adversarial decreasing-weight dense graphs trigger $\Theta(E \log V)$ runtime.
3. **LSD Radix Sort Scope & Tie-Breaking (`Kruskal::sortEdgesRadix()`):** Works strictly on fixed-width 32-bit signed integer weights (`int`), requires an extra $O(E)$ buffer (`24 MB` for 2M edges), and sorts by `weight` only without `(from, to)` secondary tie-breaking. While total MST weight is mathematically identical, the exact edge set chosen when equal-weight ties exist can differ from `Kruskal::solve()`.
4. **Adjacency-List Allocation Overhead (`Prim::buildAdjacencyList()`):** `std::vector<std::vector<std::pair<int,int>>>` allocates $V$ separate heap buffers and doubles capacity during `push_back()`, costing up to `311 ms` on `n100k_dense_capped` (more than `solveHeapFromAdjacency` itself at `200 ms`). A flat Compressed Sparse Row (CSR) layout would eliminate most of that overhead.
5. **Single-Threaded Execution & Strict Input Parser:** All solvers are single-threaded; `GraphInput::read()` intentionally rejects comments and floating-point weights to enforce deterministic integer-weighted verification.
6. **Windows-Only GUI (`src/gui/`):** The inherited GDI+ visualizer builds only under `WIN32` (`CMakeLists.txt:75`), while all core solvers, CLI, benchmarks, and 6 CTest suites are fully cross-platform (macOS/Linux/Windows).

---

## 6. Syllabus Alignment & Justification of Beyond-Syllabus Elements (Component C)

### 6.1. Appendix A Mapping (Project #21 — `Kruskal + union-find`)

| Syllabus Topic | Required Concept | Implementation & Report Evidence |
| :--- | :--- | :--- |
| **Graphs** | Undirected weighted graphs, edge list vs. adjacency list vs. adjacency matrix, connected components, MST & MSF | `src/Graph.h`, `src/Kruskal.cpp`, `src/Prim.cpp`; Vietnam 20-city MST & 23-vertex island MSF (`examples/round2/vietnam_cities*.txt`) |
| **Disjoint Sets (Union-Find)** | `findRoot()`, `unite()`, **Union by Rank** (`rank[]`), **Path Compression**, Tarjan's $O(\alpha(n))$ bound | `src/UnionFind.{h,cpp}`, `src/find_benchmark.cpp`, `output/week3_find_benchmark.csv`, Section 3.2 |
| **Greedy Algorithms** | Greedy choice property, Cut Property lemma, Exchange Argument, loop invariant | Formal proof in `WEEK3_REPORT.md` Section 6 & Section 3.1 above |
| **Sorting (L3–L4)** | Comparison sorting ($O(E \log E)$) as Kruskal's bottleneck; non-comparison sorting ($O(E)$ Radix Sort) | `Kruskal::sortEdges()` & `Kruskal::sortEdgesRadix()` in `src/Kruskal.cpp`; `output/week3_plots/radix_vs_stdsort.png` |
| **Complexity Analysis (L2)** | Big-O / Big-$\Theta$ derivation, worst-case vs. expected-case analysis, empirical crossover & memory bounds | Sections 3.2, 3.3, 4.1; `src/benchmark.cpp` |

### 6.2. Justification of Beyond-Syllabus Techniques (Criterion C3)

Every component extending beyond basic textbook Kruskal was implemented from scratch (never outsourcing core algorithms to graph libraries) and is explicitly justified:

1. **4-Pass 8-Bit LSD Radix Sort (`src/Kruskal.cpp:38–85`):** Justified by profiling data showing `std::sort` took 83%–99.88% of Kruskal's runtime. Explains why non-comparison radix sorting bypasses the $\Omega(E \log E)$ comparison lower bound for fixed-width 32-bit integers via `^ 0x80000000u` sign-bit mapping.
2. **Prim's Algorithm (Heap & Matrix MSF, `src/Prim.cpp`):** Required by the Round 2 brief to empirically locate the sparse-to-dense crossover point and independently cross-validate Kruskal's MST/MSF outputs without relying on an external graph library.
3. **64-Bit Packed Edge Deduplication (`std::unordered_set<uint64_t>` in `src/GraphGenerator.cpp:13–16`):** Replaced `std::set<std::pair<int,int>>` solely inside the test-data generator to reduce memory and cut $V=100k, E=500k$ generation time to `< 200 ms`, while keeping core MST algorithms pure and self-contained.
4. **Windows GDI+ Visualizer (`src/gui/`):** Retained from Round 1 strictly behind `if(WIN32 AND DSA_BUILD_GUI)` in `CMakeLists.txt:75` for optional visual inspection; zero core logic depends on it.

---

## 7. Verification Summary (6/6 CTest Suites PASS)

| # | Test Suite | Target | Verified Checks |
| :---: | :--- | :--- | :--- |
| 1 | `Week1Core` | `DSA_tests` | **PASS** (`8/8 checks` — hand trace, DSU modes, edge cases) |
| 2 | `Week2Validation` | `DSA_week2_tests` | **PASS** (`2,787 checks` — malformed inputs, `MAX_EDGES`, 250 random graphs) |
| 3 | `Week3Generator` | `DSA_week3_tests` | **PASS** (`45 scenarios` — generator round-trip & `solveSorted` guards) |
| 4 | `BruteForceMST` | `DSA_brute_force_tests` | **PASS** (`3` fixed fixtures `6..8` vertices + `100` random graphs across Kruskal & Prim) |
| 5 | `Round2Week2PrimAndDSU` | `DSA_round2_week2_tests` | **PASS** (`11,350 checks` macOS `clang++` / `11,335` Linux `g++`) |
| 6 | `Round2Week3VietnamAndRadix` | `DSA_round2_week3_tests` | **PASS** (`976 checks` — Vietnam MST/MSF, disruptions, Radix `INT_MIN..INT_MAX`, $K_{40}$) |

*(For the complete 4-week individual AI log, 10 oral-defense Q&A items, exact requirement-to-code line mapping, and individual reflections, see `reports/WEEK4_REPORT.md`.)*
