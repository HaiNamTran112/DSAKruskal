# Week 4 Report: Finalization, Defense Preparation, Reflections & Complete 4-Week AI Log

* **Course:** Data Structures and Algorithms (`DASA240179E_01FIE`)
* **Instructor:** Huỳnh Xuân Phụng
* **Project (#21):** Minimum Spanning Tree with Union-Find (Kruskal's Algorithm) — Final Round
* **Team Members (Round 2):**
  * Member 1: Nguyễn Võ Đăng Trình — Student ID: `25110067`
  * Member 2: Trần Hải Nam — Student ID: `25110045`
* **Submission Date:** `2026-12-30`
* **Repository:** https://github.com/HaiNamTran112/DSAKruskal
* **Week 4 Release Tag:** `week4`

---

## 1. Summary of Week 4 Work, Hours Worked & Commit Traceability

In Week 4 we finalized all documentation, verified repository hygiene, reconciled our AI tool logs across all 4 weeks (resolving the Week 3 tool-name mismatch noted in the instructor's feedback), synthesized `reports/FINAL_REPORT.md`, mapped every requirement to exact code locations, and prepared for the individual oral defense and live-modification exam.

### 1.1. Week 4 Commit Breakdown

| # | Deliverable / Week 4 Item | Owner | Key Files Changed | Commit |
| :---: | :--- | :--- | :--- | :---: |
| 1 | Add consolidated `reports/FINAL_REPORT.md` (architecture, derived complexity, experimental synthesis, limitations, and syllabus alignment) | Nguyễn Võ Đăng Trình (`25110067`) | `reports/FINAL_REPORT.md` | [`cf19af0`](https://github.com/HaiNamTran112/DSAKruskal/commit/cf19af0) |
| 2 | Finalize `README.md` with full repository structure, reproducible build/test/CLI/benchmark instructions, and report links | Trần Hải Nam (`25110045`) | `README.md` | [`133dad6`](https://github.com/HaiNamTran112/DSAKruskal/commit/133dad6) |
| 3 | Add `reports/WEEK4_REPORT.md` (10 defense Q&A, requirement-to-code mapping, individual teach-back & reflections, hours, unified 4-week AI log) and tag `week4` | Both members | `reports/WEEK4_REPORT.md` | [`week4`](https://github.com/HaiNamTran112/DSAKruskal/tree/week4) |

### 1.2. Hours Worked (Week 4 & 4-Week Cumulative Summary)

| Member | Student ID | Week 4 Tasks | Week 4 Hours | 4-Week Total |
| :--- | :---: | :--- | :---: | :---: |
| Nguyễn Võ Đăng Trình | `25110067` | Wrote `reports/FINAL_REPORT.md`, verified line-level code mappings for `Kruskal`/`Prim`/`benchmark`, authored Q&A #1–#5, self-quiz, reflection, and live-modification drills | **9 hours** | **43 hours** |
| Trần Hải Nam | `25110045` | Finalized `README.md`, audited repository cleanliness and 6/6 test reproducibility, verified line-level code mappings for `UnionFind`/`GraphInput`/`find_benchmark`/Vietnam tests, authored Q&A #6–#10, self-quiz, reflection, and unified 4-week AI log | **9 hours** | **41 hours** |
| **Team Total** | | | **18 hours** | **84 hours** |

---

## 2. Complete Requirement-to-Code Mapping

Every project and syllabus requirement maps directly to verified source locations (exact line numbers audited at tag `week4`):

| # | Requirement / Feature | Primary Owner | Exact Code Location (`file:lines`) | Verification Test / Artifact |
| :---: | :--- | :--- | :--- | :--- |
| 1 | Disjoint-Set Union (`parent[]`, `rank[]`, `setSize[]`, `UnionMode::ByRank` / `BySize` / `Naive`) | Trần Hải Nam | `src/UnionFind.h:6–34`, `src/UnionFind.cpp:5–81` | `tests/round2_week2_test.cpp:51–93` (`testUnionFindModes`) |
| 2 | Iterative Path Compression & `totalFindHops` instrumentation | Trần Hải Nam | `src/UnionFind.cpp:22–39`, `src/UnionFind.cpp:103–109` | `src/find_benchmark.cpp:48–226`, `output/week3_find_benchmark.csv` |
| 3 | Kruskal's Algorithm (`std::sort` on `(weight, from, to)` + early stop at `V - 1` + MSF) | Trần Hải Nam | `src/Kruskal.cpp:10–25`, `src/Kruskal.cpp:108–135` | `tests/test.cpp`, `tests/brute_force_test.cpp`, `tests/round2_week2_test.cpp` |
| 4 | Benchmark timing isolation (`solveSortedUnchecked` outside `validate`/`isSorted`) | Trần Hải Nam | `src/Kruskal.cpp:100–135`, `src/benchmark.cpp:136–170` | `tests/week3_test.cpp`, `output/week3_mst_benchmark.csv` |
| 5 | $O(E)$ 4-pass 8-bit LSD Radix Sort optimization (`^ 0x80000000u` + byte-skip) | Nguyễn Võ Đăng Trình | `src/Kruskal.h:14–16`, `src/Kruskal.cpp:27–85` | `tests/round2_week3_test.cpp:124–179` (`testRadixSortEdgeCases`) |
| 6 | Prim's Algorithm — Sparse Binary Min-Heap with MSF support | Nguyễn Võ Đăng Trình | `src/Prim.h:24–25`, `src/Prim.cpp:30–42`, `src/Prim.cpp:72–126` | `tests/round2_week2_test.cpp:95–251`, `tests/brute_force_test.cpp` |
| 7 | Prim's Algorithm — Dense Adjacency Matrix (`LLONG_MAX`, `MAX_MATRIX_VERTICES = 15000`, MSF) | Nguyễn Võ Đăng Trình | `src/Prim.h:11`, `src/Prim.cpp:44–70`, `src/Prim.cpp:128–179` | `tests/round2_week2_test.cpp:147–251`, `src/benchmark.cpp:189–206` |
| 8 | CLI `--algo kruskal\|prim-heap\|prim-matrix` & `edgesExamined` reporting | Nguyễn Võ Đăng Trình | `src/MSTResult.h:8–14`, `src/main.cpp:10–76` | `WEEK2_REPORT.md` §4.4, `WEEK3_REPORT.md` §9.3 |
| 9 | Raised limits (`MAX_VERTICES = 1M`, `MAX_EDGES = 20M`) & 64-bit packed `unordered_set` generator | Trần Hải Nam | `src/GraphInput.h:9–10`, `src/GraphInput.cpp:8–48`, `src/GraphGenerator.cpp:13–82` | `tests/week2_test.cpp`, `tests/round2_week2_test.cpp:190–191` |
| 10 | Scaling ($1k, 10k, 100k$), crossover sweep ($V=2k, 5k$), and adversarial dense $K_{2000}$ benchmark | Nguyễn Võ Đăng Trình | `src/benchmark.cpp:60–72`, `src/benchmark.cpp:106–395` | `output/week3_mst_benchmark.csv`, `output/week3_crossover.csv`, `tests/round2_week3_test.cpp:181–208` |
| 11 | Tarjan $O(\alpha(n))$ hop benchmark (`adversarial_chain`, `binomial_tree`, `kruskal_mixed_4n`) | Trần Hải Nam | `src/find_benchmark.cpp:19`, `src/find_benchmark.cpp:48–317` | `output/week3_find_benchmark.csv`, `output/week3_plots/find_hops_tarjan.png` |
| 12 | Real-world Vietnam 20-city MST (`3,055 km`), disruption cuts & 23-vertex island MSF (`3,215 km`) | Trần Hải Nam | `examples/round2/vietnam_cities*.txt`, `tests/round2_week3_test.cpp:62–122` | `DSA_round2_week3_tests` (`976 checks`), CLI cross-check |

---

## 3. Self-Prepared Oral Defense Q&A (10 Expected Questions & Answers)

Prepared against Appendix B (`GRAPH` + `SORT` question families and transfer topics for Defense D1–D4):

### Q1. Why does Kruskal's algorithm use Union-Find for cycle detection instead of running BFS/DFS on the partial forest $A$?
**Answer:** Checking whether adding edge $(u, v)$ creates a cycle with BFS/DFS takes $O(V)$ time per edge because the partial forest has up to $V - 1$ edges, making the cycle-check phase $O(E \cdot V)$ overall — completely destroying scalability on $V = 100{,}000$. With Union by Rank + Path Compression (`src/UnionFind.cpp:22–81`), `unite(u, v)` checks and merges components in amortized $O(\alpha(V)) \approx O(1)$ time (empirically `0.94` hops/find at $V = 100{,}000$), keeping the Union-Find pass negligible (`12.7 ms` vs `64.5 ms` sorting on `n100k_sparse`).

### Q2. Walk through the Cut Property & Exchange Argument proof in 60 seconds: why is Kruskal's greedy choice always safe?
**Answer:** Suppose current forest $A$ is a subset of some MST $T^*$ and Kruskal picks the lightest remaining edge $e = (u, v)$ that connects two distinct components. Let $S$ be the component of $u$ in $(V, A)$. No edge in $A$ crosses $(S, V \setminus S)$, and no lighter edge could cross it (otherwise Kruskal would already have merged those components earlier). If $e \notin T^*$, adding $e$ to $T^*$ creates a unique cycle containing another edge $e'$ crossing $(S, V \setminus S)$, with $e' \notin A$ and $w(e) \le w(e')$. Replacing $e'$ with $e$ produces a spanning tree $T' = (T^* \setminus \{e'\}) \cup \{e\}$ with $w(T') \le w(T^*)$ containing $A \cup \{e\}$.

### Q3. Why must we use BOTH Union by Rank and Path Compression to achieve $O(\alpha(n))$? What happens if you drop either one?
**Answer:**
* Dropping **Union by Rank** (keeping `Naive`) lets repeated merges attach large trees under single nodes; on `adversarial_chain` ($n=100k$) average hops exploded to `50,079.42` ($\Theta(n)$), and even on random `kruskal_mixed_4n` ($n=100k$) one run took `92.1 s` (`7.11B` hops).
* Dropping **Path Compression** (keeping `ByRank` only) bounds height to $\lfloor \log_2 n \rfloor$, so `findRoot()` costs $\Theta(\log n)$ — on `binomial_tree` ($n=100k$) `ByRank` still averaged `8.1437` hops/find, whereas `ByRank+PC` flattened it to `1.7787` hops/find.
* Combining both gives Tarjan's $O(\alpha(n))$ amortized bound (`0.9408` hops/find on `kruskal_mixed_4n` at $n = 100k$).

### Q4. Why did `Naive` and `ByRank` report the exact same `totalFindHops` (`814,374`) on `binomial_tree`? Is that a bug?
**Answer:** Not a bug — it is a consequence of tree symmetry. In `src/find_benchmark.cpp:116–120`, the pairwise merge loop (`step = 1, 2, 4, ...`) always merges two subtrees of **identical rank and height**. On a rank tie, `ByRank` (`src/UnionFind.cpp:54–64`) keeps `firstRoot` as parent and attaches `secondRoot` underneath, which is identical to `Naive` (`parent[secondRoot] = firstRoot`). Both modes therefore construct the exact same depth-$\lfloor \log_2 n \rfloor$ binomial tree, isolating Path Compression cleanly.

### Q5. On random dense graphs ($V = 2{,}000,\ d = 90\%$), why did `Prim-Heap` ($O(E \log V)$) beat `Prim-Matrix` ($O(V^2)$), and how did you prove the worst-case flip?
**Answer:** In `src/Prim.cpp:116–118`, `minHeap.push()` executes only when `weight < bestWeight[next]`. On uniform random edge weights, the $k$-th edge inspected to an unvisited vertex sets a new minimum with probability $1/k$, so expected heap pushes are $O(V \ln V)$ rather than $\Theta(E)$ — giving expected $O(E + V \log^2 V)$ time. Meanwhile, the 32 MB `long long` adjacency matrix incurs heavy L3 cache misses. To prove worst-case theory, we built `generateAdversarialPrimHeapDense(2000)` (`src/benchmark.cpp:60–72`) where spine edges `(i, i+1) = 1` and non-spine edges `(i, j) = (V - i) + 10` strictly decrease; every single edge pushes onto the heap, making `Prim-Heap` collapse to `328.68 ms` while `Prim-Matrix` stayed at `16.07 ms` (**20.5× faster**).

### Q6. Why can `Kruskal::sortEdgesRadix()` beat the $\Omega(E \log E)$ sorting lower bound, and why does it XOR weights with `0x80000000u`?
**Answer:** The $\Omega(E \log E)$ lower bound applies only to **comparison-based** sorting algorithms (decision tree height $\log_2(E!)$). Because `Edge::weight` is a fixed-width 32-bit integer, 4-pass 8-bit LSD Radix Sort inspects raw byte digits directly into 256 counting buckets in $O(4(E + 256)) = O(E)$ time — no element-to-element comparisons occur. XORing with `0x80000000u` (`src/Kruskal.cpp:54`) flips bit 31 (the sign bit in two's complement), mapping `INT_MIN` (`0x80000000`) to `0x00000000` and `INT_MAX` (`0x7FFFFFFF`) to `0xFFFFFFFF`, so unsigned byte sorting preserves exact signed `int32` order.

### Q7. Is `Kruskal::sortEdgesRadix()` stable? Does stability affect MST total weight?
**Answer:** Yes, LSD Radix Sort is **stable** because each pass computes prefix-sum `offsets[256]` left-to-right and increments `offsets[byteVal]++` in input order (`src/Kruskal.cpp:67–77`). However, stability is **not required** for MST optimality: any permutation of equal-weight edges yields the exact same optimal `totalWeight` (guaranteed by the Cut Property / Cycle Property), though different tie-breaking orders may pick different valid MSTs. `Kruskal::solve()` still uses `std::sort` on `(weight, from, to)` to guarantee deterministic edge selection across runs.

### Q8. How do Kruskal and Prim handle negative weights, parallel edges, self-loops, and disconnected graphs (MSF)?
**Answer:**
* **Negative weights:** Both algorithms depend only on relative ordering of weights (not non-negativity like Dijkstra), so negative weights (down to `INT_MIN`) work identically; `MSTResult::totalWeight` uses `long long` to prevent 32-bit overflow.
* **Self-loops:** Kruskal rejects them via `findRoot(u) == findRoot(v)`; Prim skips `edge.from == edge.to` during graph build (`src/Prim.cpp:35, 58`).
* **Parallel edges:** Kruskal naturally picks the minimum-weight copy first and rejects heavier copies as cycles; `Prim::buildAdjacencyMatrix` keeps `w < matrix.weights[u*n + v]`; `Prim::solveHeap` ignores heavier parallel edges via `weight < bestWeight[next]`.
* **Disconnected graphs (MSF):** Kruskal scans all edges without requiring connectivity and finishes with `groups.getComponentCount()` components; both Prim variants wrap the inner tree growth in an outer loop over all `0..V-1` unvisited vertices (`src/Prim.cpp:89`, `146`) to span every component.

### Q9. *(Transfer Question — Syllabus Neighbor: Shortest Paths / Dijkstra vs. Prim)* Prim's heap loop looks almost identical to Dijkstra's algorithm. What single line differentiates them, and why does Prim work with negative weights while Dijkstra fails?
**Answer:** In `src/Prim.cpp:116–118`, Prim relaxes an unvisited neighbor using the **single edge weight** `weight < bestWeight[next]`, whereas Dijkstra relaxes using the **cumulative path distance** `dist[u] + weight < dist[next]`. Dijkstra fails on negative edges because once a vertex $u$ is finalized, a later path through a negative edge could reduce `dist[u]`. Prim never relies on path sums — it relies on the **Cut Property**, which holds under any constant shift $w'(e) = w(e) + C$ to all edge weights (shifting every spanning tree's weight by $(V - 1)C$ preserves the exact same ordering of all spanning trees).

### Q10. *(Live-Modification Readiness)* How would you modify our codebase in under 5 minutes to (a) compute a **Maximum Spanning Forest**, or (b) detect and report the **first cycle-forming edge** in Kruskal?
**Answer:**
* **(a) Maximum Spanning Forest:**
  1. In `src/Kruskal.cpp:10–18`, flip `first.weight < second.weight` to `first.weight > second.weight` (or in `sortEdgesRadix`, invert the key via `~key` after flipping the sign bit).
  2. In `src/Prim.cpp`: change `HeapItem::operator>` to `<` (or use `std::less<HeapItem>`), initialize `bestWeight` / `minWeight` to `LLONG_MIN`, and flip `<` to `>` on lines 64, 116, 150, and 169.
  3. Add a unit test on `hand_trace_6v.txt` verifying total weight increases and edges remain acyclic.
* **(b) Detect & report first cycle-forming edge:** In `src/Kruskal.cpp:119–131`, add an `else` branch to `if (groups.unite(edge.from, edge.to))` that records `edge` (the first edge rejected because `findRoot(from) == findRoot(to)`) into `MSTResult` or a dedicated vector, and update `tests/round2_week2_test.cpp` to assert that a tree returns 0 cycle edges while a graph with $E \ge V$ reports at least one.

---

## 4. Individual Teach-Back & Reflections (Week 4 Focus)

### 4.1. Member 1 — Nguyễn Võ Đăng Trình (`25110067`)

#### A. Self-Quiz Answers (Own Words)
1. *Where does `Prim::solveMatrix()` enforce the OOM guard, and what happens at $V = 15{,}001$?*
   In `src/Prim.h:11` (`MAX_MATRIX_VERTICES = 15000`) and `src/Prim.cpp:46–50`, `buildAdjacencyMatrix()` throws `std::invalid_argument` before allocating `n * n` elements, preventing a bad allocation crash. In `src/benchmark.cpp:189`, cases with `V > MAX_MATRIX_VERTICES` skip matrix execution and log `SKIPPED_OOM_LIMIT`.
2. *In `Kruskal::sortEdgesRadix()`, why do we check `if (src != graph.edges.data())` at line 82?*
   Because the byte-skip optimization (`src/Kruskal.cpp:61–63`) can skip an odd number of passes! Without byte-skipping, 4 swaps always return `src` to `graph.edges.data()`. When 1 or 3 passes are skipped, the sorted output ends up inside `buffer`, so `graph.edges.swap(buffer)` moves it back into `graph.edges` in $O(1)$ pointer swap without copying.
3. *Why does `Prim::solveHeap()` use `std::uint8_t` instead of `std::vector<bool>` for `visited` (`src/Prim.cpp:84`)?*
   `std::vector<bool>` is bit-packed and requires bit-masking instructions on every lookup/write; `std::vector<std::uint8_t>` gives direct byte-addressable access with faster inner-loop throughput while still using only 1 byte per vertex.

#### B. Reflection: What Was Hardest
The hardest part of the entire 4-week project was **reconciling why our Week 3 empirical crossover initially contradicted textbook theory**. When `Prim-Heap` kept beating `Prim-Matrix` even at $90\%$ density ($V = 2{,}000$), my first instinct was to suspect a timing bug in `src/benchmark.cpp`. Tracing `src/Prim.cpp:116` revealed that uniform random weights rarely trigger `minHeap.push()`, making the real workload $O(E + V \log^2 V)$ instead of worst-case $O(E \log V)$. Designing `generateAdversarialPrimHeapDense()` from scratch and watching `Prim-Heap` jump 13.6× to `328.68 ms` while `Prim-Matrix` held at `16.07 ms` was the most rewarding moment of the course because it turned abstract asymptotic notation into something measurable.

#### C. What I Would Change With 2 More Weeks
1. **Replace lazy-push `std::priority_queue` with a custom Indexed 4-ary Min-Heap (`decreaseKey`):** Caps heap size at $V$ instead of $E$ and eliminates stale pops, letting us measure directly how much of `Prim-Heap`'s `328.68 ms` adversarial collapse comes from heap bloat vs. cache misses.
2. **Switch `Prim::AdjacencyList` to a flat Compressed Sparse Row (CSR) array:** Our timing breakdown showed `buildAdjacencyList()` took `311 ms` on `n100k_dense_capped` — more than the solver itself (`200 ms`). A 2-pass prefix-sum CSR builder would store all neighbors in one contiguous vector, improving both build time and L1/L2 cache locality.
3. **Add a hybrid Radix/std::sort cutoff & `int64_t` weight support:** Automatically dispatch small graphs ($E < 2{,}000$) to `std::sort` (avoiding auxiliary buffer allocation) and large integer graphs to LSD Radix Sort.

---

### 4.2. Member 2 — Trần Hải Nam (`25110045`)

#### A. Self-Quiz Answers (Own Words)
1. *In `src/UnionFind.cpp:41–48`, why do we validate both `firstVertex` and `secondVertex` before calling `findRoot(firstVertex)`?*
   Because `findRoot(firstVertex)` mutates `parent[]` when Path Compression is enabled! If `secondVertex` were out of range and checked only inside the second `findRoot()`, throwing `std::out_of_range` would leave the DSU partially mutated (violating the strong exception guarantee). Checking both indices upfront keeps `unite()` atomic on invalid input.
2. *In `src/Kruskal.cpp:108–135`, why did we split `solveSorted()` and `solveSortedUnchecked()`?*
   In Round 1, `benchmark.cpp` called `solveSorted()`, which ran `GraphInput::validate()` and `Kruskal::isSorted()` ($O(E)$ linear scans) inside the timed DSU region, diluting the measured speedup of Path Compression. Splitting out `solveSortedUnchecked()` preserves safe validation for public callers and `tests/week3_test.cpp` while letting `benchmark.cpp` time pure Union-Find work accurately.
3. *On `examples/round2/vietnam_cities.txt`, why does cutting `7` Vinh–`8` Huế (`365 km`) increase MST weight by `+295 km` rather than disconnecting the graph?*
   Because the North–Central cut $(S, V \setminus S)$ between `{0..7}` and `{8..19}` has **two** crossing edges (`7–8` at `365 km` and `7–11` at `660 km`), so `7–8` is not a graph bridge. Removing `7–8` leaves `7–11` as the unique minimum crossing edge, shifting total weight by exactly `660 - 365 = +295 km` (`3,055 -> 3,350 km`).

#### B. Reflection: What Was Hardest
My hardest technical challenge was **designing `find_benchmark.cpp` so that every theoretical regime ($O(n)$, $O(\log n)$, $O(\alpha(n))$) actually appeared without crashing or timing out**. Two surprises broke my initial assumptions: first, comparing raw `findRoot()` checksums failed once `Naive` and `ByRank` picked different root IDs for the same component; second, `Naive` on 400,000 *random* unions at $n = 100{,}000$ didn't stay shallow — it blew up to `92.1 seconds` and `7.11 billion` hops because attaching a giant tree under an isolated node happens half the time. Diagnosing that with an isolated probe and introducing `NAIVE_MIXED_MAX_N = 10000` taught me how subtle experimental methodology is when testing asymptotic bounds.

#### C. What I Would Change With 2 More Weeks
1. **Benchmark Iterative Path Halving & Path Splitting vs. Two-Pass Path Compression:** Add `CompressionMode::{None, FullTwoPass, Halving, Splitting}` to `UnionFind` to compare single-pass `parent[v] = parent[parent[v]]` against our current two-pass compression on cache misses and latency per `findRoot()`.
2. **Integrate Real OpenStreetMap / Vietnam 63-Province Coordinates & Interactive Web/SVG Map Output:** Export the computed Vietnam MST and disruption reroutes directly to an SVG/GeoJSON overlay so users can visually inspect North–Central bottleneck corridors on a real map of Vietnam instead of reading edge lists.
3. **Add Property-Based Fuzzing & CI GitHub Actions Workflow:** Configure `.github/workflows/ci.yml` to compile and run all 6 CTest suites automatically on Linux (`g++`), macOS (`clang++`), and Windows (`MSVC`) on every push, preventing platform-specific regressions (such as `libstdc++` vs. `libc++` RNG check-count differences).

---

## 5. AI Declaration & Complete Unified 4-Week AI Log (Component E)

### 5.1. AI Usage Declaration & Week 3 Reconciliation Note

Both team members used AI assistants transparently throughout Weeks 1–4 for codebase auditing, algorithm/benchmark design reviews, test-case brainstorming, and report structuring. **Every line of submitted C++ code, every mathematical proof step, every hand trace, and every benchmark CSV was independently compiled (`-std=c++11 -O2 -Wall -Wextra -Werror`), verified across 6 automated test suites (`15,166` checks plus `103` brute-force graph verifications), and understood by both members.**

> **Reconciliation Note (Instructor Week 3 Feedback — System Line 6623):** In Week 3, the course portal entry (line 6623) inadvertently listed `ChatGPT / GPT 6 Luna` for Trần Hải Nam's `find_benchmark` and Vietnam city dataset tasks, whereas `reports/WEEK3_REPORT.md` recorded `Gemini`. We have audited our session records and **unified the tool record for all Week 3 and Week 4 tasks to `Gemini`** across both the repository logs below and the Week 4 course portal declaration. (Trần Hải Nam's Week 1 entry #2 remains `ChatGPT`, which was genuinely used during Week 1 brainstorming.)

### 5.2. Complete 4-Week AI Log — Member 1: Nguyễn Võ Đăng Trình (`25110067`)

| Week | # | Tool & Date | Prompt Summary | AI Output Summary | Verification Method | AI Error / Weakness & Student Modification |
| :---: | :---: | :--- | :--- | :--- | :--- | :--- |
| **W1** | 1 | Gemini (`2026-12-11`) | Audited Round 1 codebase against Round 2 brief and `rubric.pdf` to plan fixes. | Flagged `setSize[]` vs. `rank[]`, `MAX_EDGES = 2M`, `solveSorted` timing leakage, and `std::set` generator overhead. | Inspected every `src/*.{h,cpp}` line by line; traced 6-vertex graph and verified CLI output. | AI initially assumed `UnionFind.cpp` used `rank[]` and built the first trace table with `rank[]`; I checked the source, confirmed `setSize[]`, and corrected the audit and trace table. |
| **W1** | 2 | Gemini (`2026-12-11`) | Structured `WEEK1_REPORT.md`, 5 starter fixtures, and Mermaid tree traces. | Generated report template, `.txt` inputs, and Mermaid graphs. | Verified all 5 fixtures on CLI (`17, 21, 22, 19, 0`) and checked Mermaid arrows against hand trace. | AI copied Round 1 team IDs (`25110051`, `25110061`) into our Round 2 header; I replaced them with `25110067` / `25110045` and separated baseline citation. |
| **W2** | 3 | Gemini (`2026-12-16`) | Reviewed draft `Prim::solveHeap` and `solveMatrix` for parallel edges, loops, MSF, and `INT_MAX`. | Recommended `long long` matrix with `LLONG_MAX` sentinel and deterministic heap tie-breaker. | Refactored `src/Prim.cpp`, cross-checked against Kruskal on 5 fixtures + `INT_MIN`/`INT_MAX`. | Missed oversized matrix OOM guard and `<functional>` header; I added `MAX_MATRIX_VERTICES = 15000`, explicit headers, and verified MSF `componentCount`. |
| **W2** | 4 | Gemini (`2026-12-17`) | Asked for cross-validation test scenarios and clean `--algo` CLI flags in `src/main.cpp`. | Suggested defaulting to `kruskal` and testing empty, singleton, disconnected, and dense graphs. | Implemented `--algo`, wrote `tests/round2_week2_test.cpp`, ran 5 CTest suites (`11,350` checks macOS). | Suggested only comparing `totalWeight` without checking acyclicity; I wrote `verifyForestValidity()` to check acyclicity, `V - c` edges, and weight sum on every trial. |
| **W3** | 5 | Gemini (`2026-12-25`) | Designed scaling/crossover benchmark across $n = 1k, 10k, 100k$ without OOM and selected Kruskal sorting optimization. | Proposed `SKIPPED_OOM_LIMIT` guard, $V=2k/5k$ density sweep, and 4-pass 8-bit LSD Radix Sort (`^ 0x80000000u`). | Compiled `-Wall -Wextra -Werror`, ran `Round2Week3VietnamAndRadix` (`976` checks) and 24-case `DSA_benchmark`. | Default `--dense-cap 5000000` stressed memory; tuned default to `2000000` (CLI up to `20M`), added byte-skip optimization, and enforced per-trial cross-solver checks. |
| **W3** | 6 | Gemini (`2026-12-25`) | Investigated why `Prim-Heap` beat `Prim-Matrix` at 90% density and designed an adversarial dense graph. | Explained $O(V \ln V)$ expected lazy-push filtering and proposed spine weight `1` + decreasing `(V - i) + 10` edges. | Added `generateAdversarialPrimHeapDense(2000)`, unit test $K_{40}$, hand trace $K_4$; verified `Prim-Matrix` `16.07 ms` vs `Prim-Heap` `328.68 ms`. | Initial suite only tested random graphs (hiding worst-case $O(E \log V)$); I integrated `n2k_adversarial_dense` directly into `DSA_benchmark` and added `adversarial_vs_random_dense.png`. |
| **W4** | 7 | Gemini (`2026-12-30`) | Reviewed final complexity derivations, limitations list, and Appendix B defense Q&A coverage for `FINAL_REPORT.md` and `WEEK4_REPORT.md`. | Suggested explicitly justifying beyond-syllabus items (C3) and mapping every requirement to `file:line`. | Audited exact line numbers across all `src/*.{h,cpp}` and `tests/*.cpp` files; re-verified all 6/6 test suites and CSV numbers. | Caught that Week 3 report cited `src/Prim.cpp` line 117 for the lazy-push `if` guard when the exact line is `116–118`; corrected every line reference in `WEEK4_REPORT.md` and `FINAL_REPORT.md` and wrote personal reflections in my own words. |

### 5.3. Complete 4-Week AI Log — Member 2: Trần Hải Nam (`25110045`)

| Week | # | Tool & Date | Prompt Summary | AI Output Summary | Verification Method | AI Error / Weakness & Student Modification |
| :---: | :---: | :--- | :--- | :--- | :--- | :--- |
| **W1** | 1 | Gemini (`2026-12-10`) | Requested a 6-vertex example exercising all `UnionFind::unite()` branches + Mermaid traces. | Proposed 6-vertex, 9-edge graph and draft Mermaid diagrams. | Hand-traced `parent[]` & `setSize[]`, verified weight `= 21` with CLI on `hand_trace_6v_m2.txt`. | Smaller set always fell on the right so the swap branch never fired; I tuned `(0,1,5)` and `(1,4,7)` so Step 6 hits `setSize[0]=2 < setSize[2]=4`. |
| **W1** | 2 | ChatGPT (`2026-12-11`) | Asked for Prim Heap/Matrix pseudocode compatible with `MSTResult` on disconnected graphs. | Returned priority-queue Prim from vertex `0` returning an error if disconnected. | Checked brief Requirement 3 (must return MSF) and `src/MSTResult.h`. | AI treated disconnection as an error; I wrapped Prim in an outer loop over all unvisited vertices to output a complete MSF matching Kruskal. |
| **W2** | 3 | Gemini (`2026-12-16`) | Asked how to add `UnionMode::ByRank` / `Naive` and `totalFindHops` without breaking Round 1/GUI callers. | Suggested defaulted constructor parameters `enum class UnionMode` and hop counter inside `findRoot()`. | Implemented `src/UnionFind.{h,cpp}`, checked GUI/test call sites, built with `-Werror`. | Draft incremented `rank[]` even when attaching smaller rank under larger rank and skipped `setSize[]`; I fixed the `rank[r1] == rank[r2]` check and kept `setSize[]` updated. |
| **W2** | 4 | Gemini (`2026-12-17`) | Asked for faster edge deduplication in `GraphGenerator.cpp` and reviewed `benchmark.cpp` for overhead. | Suggested `unordered_set<uint64_t>` bit-packing and noted `solveSorted()` timed `validate()`/`isSorted()`. | Implemented `packEdgeKey()` and `solveSortedUnchecked()`; timed 100k/500k gen (< 200 ms) and ran tests. | Over-reserved `edges * 2` buckets and forgot `tests/week2_test.cpp` checked old `2000001` cap; I changed reserve to `edges`, added divide-by-zero guard, and updated test to `20000001`. |
| **W3** | 5 | Gemini (`2026-12-25`) | Designed `src/find_benchmark.cpp` workloads to verify Tarjan's $O(\alpha(n))$ via `totalFindHops`. *(Unified from portal line 6623.)* | Proposed `adversarial_chain`, `binomial_tree`, and `kruskal_mixed_4n` across $n = 1k \dots 100k$. | Ran `DSA_find_benchmark` (~4.0 s), inspected CSV, hand-traced 4-node chain. | Naive at $n=100k$ mixed timed out (>9 min; single probe `92.1 s`, `7.11B` hops) and root-ID checksum broke across modes; I added `NAIVE_MIXED_MAX_N = 10000`, switched to `finalComponents` equality, and documented `binomial_tree` symmetry. |
| **W3** | 6 | Gemini (`2026-12-25`) | Drafted 20-city Vietnam backbone + island MSF fixtures and Cut Property proof outline. *(Unified from portal line 6623.)* | Proposed 20-city/35-corridor graph, 23-vertex island graph, and Exchange Argument structure. | Ran `DSA_round2_week3_tests` (`976` checks) and CLI across 3 algorithms; hand-traced North–Central cut (`3,055 -> 3,350 km`). | Draft `.txt` files contained `#` comments rejected by `GraphInput::read()`; I stripped comments, moved labels to `vietnam_cities_labels.txt`, and added two disruption test cases (`3,350` & `3,370 km`). |
| **W4** | 7 | Gemini (`2026-12-30`) | Checked completeness of `README.md`, reconciled Week 1–4 AI logs, and reviewed oral-defense transfer questions. | Proposed clean repository tree in `README.md`, explicit Week 3 line-6623 reconciliation note, and Dijkstra-vs-Prim transfer Q&A. | Verified every path in `README.md` against the repo tree, re-compiled all 10 targets, and re-ran 6/6 test suites with zero warnings. | Trimmed overly verbose `README.md` sections, verified all 4 weekly report links and CLI commands directly, and wrote my self-quiz answers and 2-week improvement plan in my own words. |
