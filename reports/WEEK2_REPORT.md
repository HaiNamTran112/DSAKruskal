# Week 2 Report: Core Implementation & Verification

* **Course:** Data Structures and Algorithms (`DASA240179E_01FIE`)
* **Instructor:** Huỳnh Xuân Phụng
* **Project (#21):** Minimum Spanning Tree with Union-Find (Kruskal's Algorithm) — Final Round
* **Team Members (Round 2):**
  * Member 1: Nguyễn Võ Đăng Trình — Student ID: `25110067`
  * Member 2: Trần Hải Nam — Student ID: `25110045`
* **Submission Date:** `2026-12-17`
* **Repository:** https://github.com/HaiNamTran112/DSAKruskal
* **Week 2 Release Tag:** `week2`

---

## 1. Summary of Completed Work & Commit Traceability

After the instructor's Week 1 feedback, we fixed all the Round 1 codebase audit findings. We built both versions of Prim's algorithm (Binary Min-Heap + Adjacency List and Adjacency Matrix) with Minimum Spanning Forest (MSF) support. We also made all three solvers available through the CLI and verified them against unit tests reproducing our Week 1 hand traces as well as an exhaustive brute-force oracle.

Each team member committed their work step by step (one logical change per commit, explaining what changed and why), so every intermediate commit builds cleanly with zero warnings and passes all tests:

| # | Deliverable / Feedback Item | Owner | Key Files Changed | Commit Link |
| :---: | :--- | :--- | :--- | :--- |
| 1 | Add **Union by Rank** (`rank[]`), `UnionMode` (`ByRank`, `BySize`, `Naive`), and `totalFindHops` counter in `UnionFind` (also prepares the Week 3 Tarjan experiment) | Trần Hải Nam (`25110045`) | `src/UnionFind.h`, `src/UnionFind.cpp` | [`b22657c`](https://github.com/HaiNamTran112/DSAKruskal/commit/b22657c) |
| 2 | Add `edgesExamined` to `MSTResult`; move `validate()` and `is_sorted()` outside the timed benchmark region (`solveSortedUnchecked`) | Trần Hải Nam (`25110045`) | `src/MSTResult.h`, `src/Kruskal.{h,cpp}`, `src/benchmark.cpp` | [`d8a19fe`](https://github.com/HaiNamTran112/DSAKruskal/commit/d8a19fe) |
| 3 | Raise `GraphInput::MAX_EDGES` (`2M -> 20M`), replace `std::set` with `std::unordered_set<uint64_t>` in `GraphGenerator`, and update boundary test | Trần Hải Nam (`25110045`) | `src/GraphInput.{h,cpp}`, `src/GraphGenerator.cpp`, `tests/week2_test.cpp` | [`7e56fdc`](https://github.com/HaiNamTran112/DSAKruskal/commit/7e56fdc) |
| 4 | Implement **Prim's algorithm** (`solveHeap` + `solveMatrix` with MSF support), add `--algo` (`kruskal`, `prim-heap`, `prim-matrix`) to CLI, and update `CMakeLists.txt` | Nguyễn Võ Đăng Trình (`25110067`) | `src/Prim.h`, `src/Prim.cpp`, `src/main.cpp`, `CMakeLists.txt` | [`b292910`](https://github.com/HaiNamTran112/DSAKruskal/commit/b292910) |
| 5 | Add Round 2 Week 2 cross-validation test suite (`round2_week2_test.cpp`) and extend `brute_force_test.cpp` to verify Prim alongside Kruskal | Nguyễn Võ Đăng Trình (`25110067`) | `tests/round2_week2_test.cpp`, `tests/brute_force_test.cpp` | [`2945ee5`](https://github.com/HaiNamTran112/DSAKruskal/commit/2945ee5) |

> **Commit Split Summary (3 commits each):** Trần Hải Nam (`25110045`) authored Commits #1–#3 (Round 1 audit fixes: DSU, benchmark isolation, `MAX_EDGES`/generator). Nguyễn Võ Đăng Trình (`25110067`) authored Commits #4–#5 (Prim Heap/Matrix + CLI, Week 2 cross-validation & brute-force tests) plus Commit #6 (`reports/WEEK2_REPORT.md` and tag `week2`).
>
> **Note on Audit Item #4 (`src/find_benchmark.cpp`):** The DSU counters behind this item (`UnionMode::Naive` and `totalFindHops` counting in `findRoot()`) are finished and unit-tested in Commit #1. The interleaved `unite`/`find` benchmark driver itself is planned for Week 3, along with the full Kruskal vs. Prim scaling benchmarks.

---

## 2. Technical Implementation Details & False Starts / Fixes

### 2.1. Resolving Round 1 Audit Findings — Member 2 (Trần Hải Nam, `25110045`)

1. **Union by Rank & DSU Counters (`src/UnionFind.{h,cpp}`):**
   * We added an enum called `UnionMode` with three options: `ByRank`, `BySize`, and `Naive`. The default option is now `UnionMode::ByRank`. The old option `UnionMode::BySize` is still available for Round 1 compatibility, and `Naive` is kept for Week 3 Tarjan comparisons that need an unbalanced baseline.
   * We kept all existing constructors working. Calls such as `UnionFind(n)` and `UnionFind(n, compression)` still compile and pass for legacy tests and the Windows GUI.
   * We added `totalFindHops` along with `getTotalFindHops()` and `resetFindHops()` inside `findRoot()`. These count parent-pointer steps directly, giving us a clear measurement of work done without changing the overall complexity.

2. **Benchmark Timing Isolation & `edgesExamined` (`src/MSTResult.h`, `src/Kruskal.{h,cpp}`, `src/benchmark.cpp`):**
   * We added `std::size_t edgesExamined = 0` to `MSTResult`. This lets Kruskal and both Prim versions report how many edges they inspect on the same graph.
   * `Kruskal::solveSorted()` still checks that the graph is valid and that the edges are sorted, so the boundary tests in `tests/week3_test.cpp` keep passing. We added `Kruskal::solveSortedUnchecked()` specifically for timing the pure Union-Find pass.
   * We moved `GraphInput::validate()`, `Kruskal::isSorted()`, and input copying out of the timed sections in `src/benchmark.cpp`. This ensures `pass_off_ms` and `pass_on_ms` measure only the Union-Find work.

3. **Edge Limit & Generator Memory Optimization (`src/GraphInput.{h,cpp}`, `src/GraphGenerator.cpp`):**
   * We raised `GraphInput::MAX_EDGES` from `2,000,000` to `20,000,000` and updated `tests/week2_test.cpp` to reject graphs above the new limit (`2000001` to `20000001`).
   * Instead of a `std::set` of pairs, `GraphGenerator.cpp` now uses a `std::unordered_set<std::uint64_t>` where each integer packs an edge as `(a << 32) | b`. This keeps the same random-seed determinism while running faster and using less memory on large graphs (generating 100,000 vertices and 500,000 edges now takes less than 200 ms).

### 2.2. Prim's Algorithm, MSF Support & Cross-Validation — Member 1 (Nguyễn Võ Đăng Trình, `25110067`)

1. **Sparse Variant — Binary Min-Heap + Adjacency List (`Prim::solveHeap` / `solveHeapFromAdjacency`):**
   * Builds an adjacency list of neighbors for every vertex, ignoring self-loops while keeping parallel edges so relaxation still picks the lightest one. It then runs a `std::priority_queue` using lazy deletion.
   * Wraps the heap loop inside an outer loop over every vertex from `0` to `V - 1`. If the graph is disconnected, the algorithm still builds a complete Minimum Spanning Forest and reports the exact `componentCount`, matching Kruskal.

2. **Dense Variant — Adjacency Matrix (`Prim::solveMatrix` / `solveMatrixFromMatrix`):**
   * Allocates a flat `V x V` matrix of 64-bit integers (`long long`), with every entry initialized to `LLONG_MAX`. When parallel edges exist, only the smallest weight is stored. Using `long long` avoids overflow or sentinel collisions even when edge weights reach `INT_MAX` or `INT_MIN`.
   * Enforces a limit of 15,000 vertices (`MAX_MATRIX_VERTICES = 15000`) to prevent accidental multi-gigabyte allocations.
   * Scans the matrix linearly in $O(V^2)$ time. Whenever a newly selected vertex has no parent yet (`parent[chosen] == -1`), `componentCount` is incremented.

3. **CLI Integration (`src/main.cpp`):**
   * Added `--algo kruskal`, `--algo prim-heap`, and `--algo prim-matrix`, plus `--help` to show usage. If no flag is passed, the program defaults to `kruskal`, keeping Round 1 CLI behavior unchanged. It also prints `Edges examined`.

4. **Unit & Cross-Validation Tests (`tests/round2_week2_test.cpp`, `tests/brute_force_test.cpp`):**
   * `tests/brute_force_test.cpp` checks all spanning-tree combinations on graphs with 6 to 8 vertices plus 100 random graphs, verifying that `Kruskal`, `PrimHeap`, and `PrimMatrix` all produce the exact minimum weight.
   * `tests/round2_week2_test.cpp` checks all three DSU modes (`ByRank`, `BySize`, `Naive`) including deep chain cases, reproduces both Week 1 hand traces (`hand_trace_6v.txt`, `hand_trace_6v_m2.txt`) and the 3 disconnected fixtures in `examples/round2/`, tests extreme `INT_MIN`/`INT_MAX` weights, verifies `solveSortedUnchecked`, and cross-checks 60 random sparse, dense, and disconnected graphs.

### 2.3. False Starts, Bugs Encountered & Fixes

During Week 2 development, we ran into four concrete issues and fixed them before tagging `week2`:
1. **Broken Round 1 boundary test after raising `MAX_EDGES`:** When we raised `GraphInput::MAX_EDGES` to `20,000,000`, `DSA_week2_tests` immediately failed on the legacy rejection string `"2 2000001"` because `2,000,001` became valid. We updated that test input to `"2 20000001"` so the boundary check remains active.
2. **Sentinel collision in `Prim::AdjacencyMatrix`:** An early draft stored edge weights in `std::vector<int>` with `INT_MAX` meaning "no edge." When we tested extreme 32-bit weights (`INT_MAX` and `INT_MIN`), edges with weight `2147483647` were silently ignored. Switching the matrix to `std::vector<long long>` initialized to `LLONG_MAX` solved the issue cleanly.
3. **Commit boundary conflict on `src/main.cpp`:** Initially, Commit #2 (Member 2 — Trần Hải Nam) modified `src/main.cpp` to print `Edges examined`, which overlapped with Member 1's (Nguyễn Võ Đăng Trình) Commit #4 (`--algo` integration). We kept Commit #2 scoped strictly to `MSTResult`/`Kruskal`/`benchmark` and put all CLI edits in Commit #4 so every intermediate commit compiles and passes tests on its own.
4. **Missing C++11 headers & zero-division guard:** Strict review before final packaging caught missing direct includes (`<functional>` in `src/Prim.cpp`, `<algorithm>` in `tests/round2_week2_test.cpp`, `<string>` in `tests/brute_force_test.cpp`, and `<cstddef>`) that compiled on Linux `g++` only via transitive includes and could break on macOS `clang++` (`libc++`) or MSVC. We added every header explicitly and also guarded `passOffMed / passOnMed` in `src/benchmark.cpp` against division by zero.

---

## 3. Draft Complexity Derivation & Individual Teach-Back

### 3.1. Draft Complexity Analysis (Time & Space Derivation)

Let $V = |V|$ be the number of vertices and $E = |E|$ be the number of edges.

1. **Kruskal's Algorithm (`src/Kruskal.cpp`, `src/UnionFind.cpp`):**
   * **Input validation & copying:** `GraphInput::validate()` scans all $E$ edges in $O(E)$; copying the edge vector takes $O(E)$.
   * **Sorting (`Kruskal::sortEdges`):** `std::sort` on `std::vector<Edge>` performs $O(E \log E)$ comparisons. Since $E \le V^2$ for simple graphs, $\log E = O(\log V)$ on simple graphs.
   * **Union-Find pass (`solveSortedUnchecked`):** Initializing `parent[]`, `rank[]`, and `setSize[]` takes $O(V)$. The main loop examines at most $E$ edges (stopping early once $V - 1$ edges are accepted) and runs at most $2E$ `findRoot()` calls plus $V - 1$ successful root merges. With Union by Rank and Path Compression, Tarjan's bound gives $O((V + E)\,\alpha(V))$ total time for the DSU pass, where $\alpha(V) \le 4$ for any practical graph size.
   * **Total Time & Space:**
     $$T_{\text{Kruskal}}(V, E) = O(E \log E + (V + E)\,\alpha(V)) = O(E \log E), \qquad S_{\text{Kruskal}}(V, E) = O(V + E).$$
     For the isolated benchmark pass (`solveSortedUnchecked`), sorting is excluded, leaving $O(V + E\,\alpha(V))$.

2. **Prim's Algorithm — Binary Min-Heap + Adjacency List (`Prim::solveHeap`):**
   * **Graph conversion (`buildAdjacencyList`):** Validates and inserts both endpoints of each non-loop edge into `adj[]` in $O(V + E)$ time and $O(V + E)$ space.
   * **MSF outer loop & heap extraction:** Each vertex is popped and finalized once ($V$ active extractions). Whenever a vertex $u$ is finalized, all of its incident adjacency entries are scanned. Across the whole graph, every undirected edge is scanned twice (once from each endpoint), giving $2E$ edge inspections.
   * **Lazy-deletion heap operations:** At most $2E$ relaxations push entries into `std::priority_queue`, so the heap size is $O(E)$ and each `push`/`pop` takes $O(\log E)$ (which is $O(\log V)$ for simple graphs). Stale entries are popped and skipped in $O(\log E)$ each.
   * **Total Time & Space:**
     $$T_{\text{Prim-Heap}}(V, E) = O((V + E)\log V), \qquad S_{\text{Prim-Heap}}(V, E) = O(V + E).$$

3. **Prim's Algorithm — Adjacency Matrix (`Prim::solveMatrix`):**
   * **Matrix construction (`buildAdjacencyMatrix`):** Allocates $V^2$ `long long` entries initialized to `LLONG_MAX` and writes the minimum weight for each edge in $O(V^2 + E)$ time and $O(V^2)$ space.
   * **Main loop ($V$ iterations):** In each iteration, finding the unvisited vertex `chosen` with minimum `minWeight[v]` scans all $V$ vertices in $O(V)$. Updating neighbors scans row `chosen` across all unvisited columns (examining $\sum_{k=0}^{V-1} (V - 1 - k) = \frac{V(V - 1)}{2}$ entries in total).
   * **Total Time & Space:**
     $$T_{\text{Prim-Matrix}}(V, E) = O(V^2 + E) = O(V^2) \text{ (simple graphs)}, \qquad S_{\text{Prim-Matrix}}(V, E) = O(V^2).$$

#### Summary & Expected Crossover (to Verify in Week 3)

| Algorithm | Time Complexity | Space Complexity | `edgesExamined` Pattern | Best Regime |
| :--- | :---: | :---: | :---: | :--- |
| **Kruskal (Rank + Compression)** | $O(E \log E)$ | $O(V + E)$ | $\le E$ (early exit at $V - 1$ edges) | Sparse graphs ($E = O(V)$); pre-sorted edge lists |
| **Prim (Binary Heap + Adj. List)** | $O((V + E)\log V)$ | $O(V + E)$ | Always $2E$ (all directed adjacency entries) | Sparse to moderately dense graphs |
| **Prim (Adjacency Matrix)** | $O(V^2)$ | $O(V^2)$ | Always $\frac{V(V - 1)}{2}$ (independent of $E$) | Dense graphs ($E = \Omega(V^2 / \log V)$) where sorting/heap $\log V$ overhead dominates |

* **Crossover prediction:** Comparing $O(V^2)$ against $O(E \log V)$, Prim Matrix should overtake both Kruskal and Prim Heap once edge count exceeds $E \approx c \cdot \frac{V^2}{\log_2 V}$ (and because Kruskal's `std::sort` has lower constant factors than `priority_queue` on sparse edge lists, Kruskal should stay faster on very sparse graphs while Prim Matrix wins clearly at high density — as already hinted by our Week 2 smoke test on $V = 1{,}000,\ E = 400{,}000$).

---

### 3.2. Individual Teach-Back — Member 1 (Nguyễn Võ Đăng Trình, `25110067`)

#### A. Line-Level Explanation of Core Routines (`src/Prim.cpp`)
* **`Prim::solveHeapFromAdjacency(const AdjacencyList& adj)` (`src/Prim.cpp`, lines 77–126):**
  * **Lines 78–87:** Handle empty graphs (`n == 0`), initialize `visited[n] = 0`, `bestWeight[n] = LLONG_MAX`, the min-heap `minHeap` ordered by `HeapItem::operator>` (tie-breaking on `weight`, then `to`, then `from`), and reserve `n - 1` edges.
  * **Lines 89–95 (Outer MSF loop):** Iterate `start` from `0` to `n - 1`. Whenever `!visited[start]`, a new connected component is discovered: increment `result.componentCount`, set `bestWeight[start] = 0`, and push `{0, start, -1}` (`from = -1` marks the component root).
  * **Lines 97–109 (Inner heap loop):** Pop the lightest `HeapItem` from `minHeap`. Lines 101–103 discard stale heap entries if `visited[current.to]` is already `1`. Line 104 finalizes `current.to`. If `current.from != -1` (lines 106–109), append the accepted edge and add its weight to `result.totalWeight`.
  * **Lines 111–120 (Neighbor relaxation):** Loop through `adj[current.to]`, incrementing `result.edgesExamined` for every adjacency entry checked (line 115). If `next` is unvisited and `weight < bestWeight[next]`, update `bestWeight[next]` and push `{weight, next, current.to}` onto `minHeap`.
  * **Lines 124–125:** Set `hasSpanningTree = (componentCount == 1)` and return `result`.
* **`Prim::solveMatrixFromMatrix(const AdjacencyMatrix& matrix)` (`src/Prim.cpp`, lines 133–179):**
  * **Lines 134–144:** Return early if `n == 0`; allocate `visited[n] = 0`, `minWeight[n] = LLONG_MAX`, and `parent[n] = -1`.
  * **Lines 146–154 (Minimum-key selection):** Run `n` iterations, one per vertex. The inner scan (lines 149–154) picks the unvisited vertex `chosen` with the smallest `minWeight[v]` (or the first unvisited vertex if all remaining vertices have `LLONG_MAX`).
  * **Lines 156–162 (Accept vertex / component boundary):** Mark `visited[chosen] = 1`. If `parent[chosen] == -1`, `chosen` has no edge from any previously visited vertex, so it starts a new connected component (`++result.componentCount`). Otherwise, append `{parent[chosen], chosen, minWeight[chosen]}` and add to `result.totalWeight`.
  * **Lines 164–174 (Row relaxation):** Compute `rowOffset = chosen * n` and scan all unvisited columns `v`. Line 167 increments `result.edgesExamined`; lines 168–172 update `minWeight[v]` and `parent[v] = chosen` whenever `w < minWeight[v]`.
  * **Lines 177–178:** Set `hasSpanningTree = (componentCount == 1)` and return `result`.

#### B. Loop Invariants (Member 1)
1. **`Prim::solveHeapFromAdjacency()` — Inner `while` Loop (`src/Prim.cpp`, lines 97–121):**
   * *Invariant:* At the start of each iteration within a component, the edges added during this component form a Minimum Spanning Tree of the currently visited vertices in that component. For every unvisited vertex `v` adjacent to at least one visited vertex, `bestWeight[v]` equals the lightest edge weight crossing the cut `(Visited, Unvisited)` into `v`, and a `HeapItem` with that exact weight is present in `minHeap` (any heavier entries for `v` in `minHeap` are stale and ignored at line 101).
   * *Maintenance & termination:* Popping the first unvisited vertex `current.to` chooses the lightest edge crossing the cut `(Visited, Unvisited)` (safe by the Cut Property). Relaxing `adj[current.to]` restores `bestWeight[]` for all newly reachable or improved neighbors. Because at most $2E$ items are pushed and each iteration pops one item, the `while` loop terminates once the entire component is visited, and the outer loop (`0..n-1`) guarantees all components are covered.
2. **`Prim::solveMatrixFromMatrix()` — Main `for` Loop (`src/Prim.cpp`, lines 146–175):**
   * *Invariant:* Before iteration `step` ($0 \le \text{step} \le n$), exactly `step` vertices have `visited[v] == 1`; `result.edges` is a Minimum Spanning Forest on the subgraph induced by those visited vertices with `result.componentCount` trees; and for every unvisited vertex `v`, `minWeight[v]` equals the minimum weight of any edge connecting a visited vertex to `v` (or `LLONG_MAX` if none exists), achieved by `parent[v]`.
   * *Maintenance & termination:* Selecting `chosen` with minimal `minWeight[chosen]` either opens a new component (`parent[chosen] == -1`) or adds the lightest edge crossing the cut from visited to unvisited vertices. Scanning row `chosen` restores `minWeight[]` and `parent[]` for all remaining unvisited vertices. After `step == n`, all vertices are visited and `result.edges` is a complete MSF.

#### C. Design Decisions in My Own Words
* **Why lazy deletion is safe in `Prim::solveHeap`:** `std::priority_queue` has no in-place `decrease-key`, so pushing a lighter duplicate and skipping already-visited pops (`if (visited[current.to]) continue;`) preserves correctness in $O((V + E)\log V)$ without building a custom indexed heap.
* **Why `edgesExamined` differs across the three solvers:** On `hand_trace_6v.txt` ($V = 6, E = 9$), Kruskal stops early after checking only 6 sorted edges because it already has $V - 1 = 5$ MST edges. Prim Heap inspects every directed entry in the adjacency list once per endpoint ($2E = 18$). Prim Matrix scans every unvisited column for every chosen vertex, checking $\frac{V(V - 1)}{2} = 15$ matrix cells even if the graph has zero edges (`disconnected_no_edges.txt` still checks `15` cells).

---

### 3.3. Individual Teach-Back — Member 2 (Trần Hải Nam, `25110045`)

#### A. Line-Level Explanation of Core Routines (`src/UnionFind.cpp`, `src/Kruskal.cpp`)
* **`UnionFind::findRoot(int vertex)` (`src/UnionFind.cpp`, lines 22–39):**
  * **Lines 23–25:** Check that `vertex` is inside `[0, parent.size() - 1]` and throw `std::out_of_range` otherwise.
  * **Lines 26–30 (Pass 1 — locate root & count hops):** Start with `root = vertex` and follow `root = parent[root]` until hitting a self-parent (`parent[root] == root`). Each pointer step increments `totalFindHops` so we can measure real traversal cost in Week 3.
  * **Lines 31–37 (Pass 2 — iterative path compression):** If `useCompression` is enabled, walk the same path from `vertex` until `parent[vertex] == root`, saving `nextVertex = parent[vertex]` before rewriting `parent[vertex] = root`. Using an iterative loop avoids recursion stack overflow on deep chains in `UnionMode::Naive`.
  * **Line 38:** Return the representative `root`.
* **`UnionFind::unite(int firstVertex, int secondVertex)` (`src/UnionFind.cpp`, lines 41–81):**
  * **Lines 43–47:** Validate both endpoints upfront before any `findRoot()` call can compress a path.
  * **Lines 48–52:** Find `firstRoot` and `secondRoot`; if they match, the two vertices are already connected, so return `false` (adding this edge would create a cycle).
  * **Lines 54–64 (`UnionMode::ByRank`):** If `rank[firstRoot] < rank[secondRoot]`, swap the two roots so the shorter tree always attaches under the taller one (`parent[secondRoot] = firstRoot`). Update `setSize[firstRoot]` for consistency, and increment `rank[firstRoot]` **only** when `rank[firstRoot] == rank[secondRoot]`.
  * **Lines 65–77 (`BySize` & `Naive`):** Keep Round 1's `setSize[]` rule under `BySize`, and attach `secondRoot` directly under `firstRoot` without balancing under `Naive`.
  * **Lines 79–80:** Decrement `componentCount` and return `true`.
* **`Kruskal::solveSortedUnchecked(...)` (`src/Kruskal.cpp`, lines 41–68):**
  * **Lines 42–46:** Initialize `MSTResult` with `componentCount = graph.vertexCount` and return immediately for an empty graph (`V == 0`).
  * **Lines 47–50:** Construct `UnionFind groups(graph.vertexCount, useCompression, mode)` and reserve `V - 1` slots in `result.edges`.
  * **Lines 52–64:** Iterate through the pre-sorted edges in ascending `(weight, from, to)` order. Line 54 increments `result.edgesExamined` for every edge inspected. Line 55 calls `groups.unite(edge.from, edge.to)`; when it returns `true`, lines 56–58 append `edge`, accumulate `result.totalWeight` (in 64-bit `long long`), and increment `selectedEdgeCount`. Lines 60–62 stop early as soon as `selectedEdgeCount == V - 1`.
  * **Lines 65–67:** Record final `componentCount` and `hasSpanningTree = (componentCount == 1)` and return `result`.

#### B. Loop Invariants (Member 2)
1. **`UnionFind::findRoot()` — Root-Search Loop (`src/UnionFind.cpp`, lines 27–30):**
   * *Invariant:* At the start of each iteration, `root` is an ancestor of the original `vertex` (hence belongs to the same disjoint set), and `totalFindHops` has increased by the exact number of parent edges traversed from `vertex` to `root`.
   * *Termination & postcondition:* Because every `unite()` links one root under a distinct root, the parent pointers form a rooted forest with no non-trivial cycles; the loop terminates with `parent[root] == root`, so `root` is the unique representative of `vertex`'s set.
2. **`UnionFind::findRoot()` — Path-Compression Loop (`src/UnionFind.cpp`, lines 32–36):**
   * *Invariant:* Every node strictly before `vertex` on the original path now points directly to `root`, while `vertex` and all remaining nodes after it still reach `root` without changing any vertex's set membership.
3. **`Kruskal::solveSortedUnchecked()` — Main Edge Loop (`src/Kruskal.cpp`, lines 52–64):**
   * *Invariant:* Before inspecting `graph.edges[index]`, `result.edges` is an acyclic subset of some Minimum Spanning Forest (MSF) of `graph`, its edge weights sum to `result.totalWeight`, `selectedEdgeCount == result.edges.size()`, `result.edgesExamined == index`, and `groups` partitions `0..V-1` into the exact connected components formed by `result.edges` (with `groups.getComponentCount() == V - selectedEdgeCount`).
   * *Maintenance & termination:* If `groups.unite(u, v)` returns `false`, `(u, v)` connects two vertices already in the same component and is safely skipped. If it returns `true`, `(u, v)` is the lightest remaining edge crossing between two distinct components (Cut Property), so adding it preserves the MSF-subset property. When the loop ends (either at `selectedEdgeCount == V - 1` or `index == edgeCount`), `result.edges` is a complete MSF.

#### C. Design Decisions in My Own Words
* **Union by Rank vs. Union by Size:** Attaching a lower-rank root under a higher-rank root never increases height, so by induction a tree of rank $r$ has at least $2^r$ vertices, bounding height by $\lfloor \log_2 V \rfloor$ even without path compression.
* **Why `solveSortedUnchecked()` matters for honest benchmarking:** Calling `GraphInput::validate()` and `std::is_sorted()` inside the timed section of `benchmark.cpp` added two $O(E)$ scans that diluted the measured path-compression speedup. Keeping `solveSorted()` safe for regular callers while timing `solveSortedUnchecked()` isolates the Union-Find pass cleanly.
* **Why `std::unordered_set<uint64_t>` speeds up `GraphGenerator`:** Packing `(a, b)` into `(uint64_t(a) << 32) | uint32_t(b)` with `seen.reserve(options.edges)` replaces $O(\log E)$ red-black tree allocations (`std::set`) with $O(1)$ average hash lookups.
---

## 4. Build Instructions & Verification Results

### 4.1. Reproducible Build, Test & CLI Commands

```bash
# Set up and compile every target in Release mode
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

# Run all 5 automated CTest suites
ctest --test-dir build --output-on-failure

# Run the CLI with Kruskal, Prim (Heap), and Prim (Matrix) on the same fixture
./build/DSA --algo kruskal     < examples/round2/disconnected_2comp.txt
./build/DSA --algo prim-heap   < examples/round2/disconnected_2comp.txt
./build/DSA --algo prim-matrix < examples/round2/disconnected_2comp.txt
```

### 4.2. Automated Test Suite Results (5/5 Suites PASS)

All 9 targets compile cleanly under C++11 with `-Wall -Wextra -Werror` (zero warnings):

| Test Suite | Coverage | Result |
| :--- | :--- | :--- |
| `DSA_tests` (`Week1Core`) | Round 1 Union-Find compression off/on, small MST, singleton, empty, disconnected | **PASS** (8/8 checks) |
| `DSA_week2_tests` (`Week2Validation`) | Malformed input rejection (updated `MAX_EDGES + 1`), edge cases, 250 random graphs | **PASS** (2,787 checks) |
| `DSA_week3_tests` (`Week3Generator`) | Deterministic generator, round-trip I/O, `solveSorted` rejection on unsorted input | **PASS** (45 scenarios) |
| `DSA_brute_force_tests` (`BruteForceMST`) | Exact enumeration oracle on `V = 6..8` fixtures + 100 random graphs vs. **Kruskal, PrimHeap, and PrimMatrix** | **PASS** |
| `DSA_round2_week2_tests` (`Round2Week2PrimAndDSU`) | DSU `ByRank`/`BySize`/`Naive` hops, Week 1 hand-trace reproduction (`BySize` swap + 5 `examples/round2/` fixtures), `INT_MIN`/`INT_MAX` weights, 60 random connected/disconnected/dense graphs | **PASS** (11,335 checks) |

### 4.3. Round 2 Fixture Cross-Check (`examples/round2/`)

Unit test `testRound2Fixtures()` in `tests/round2_week2_test.cpp` reproduces both Week 1 hand-traced graphs and verifies all three constructed disconnected graphs across Kruskal, Prim Heap, and Prim Matrix:

| Fixture | `V / E` | Total Weight (`Kruskal = PrimHeap = PrimMatrix`) | Components | `edgesExamined` (`Kruskal / PrimHeap / PrimMatrix`) |
| :--- | :---: | :---: | :---: | :---: |
| `hand_trace_6v.txt` (Week 1 M1 trace) | `6 / 9` | `17` | `1` | `6 / 18 / 15` |
| `hand_trace_6v_m2.txt` (Week 1 M2 trace) | `6 / 9` | `21` | `1` | `6 / 18 / 15` |
| `disconnected_2comp.txt` | `8 / 9` | `22` | `2` | `9 / 18 / 28` |
| `disconnected_mixed.txt` | `8 / 6` | `19` | `4` | `6 / 12 / 28` |
| `disconnected_no_edges.txt` | `6 / 0` | `0` | `6` | `0 / 0 / 15` |

### 4.4. Verbatim Test & CLI Output Log

```text
$ ./build/DSA_tests
PASS: Union-Find without compression
PASS: Union-Find with compression
PASS: Hand-traced MST without compression
PASS: Hand-traced MST with compression
PASS: Single vertex
PASS: Empty graph
PASS: Disconnected graph
PASS: Attach smaller group to larger group
RESULT: 8/8 checks passed.

$ ./build/DSA_week2_tests
PASS: 2787 checks (250 random graphs, both compression modes).

$ ./build/DSA_week3_tests
PASS: 45 generator scenarios, round trips, sorted pass and boundary cases.

$ ./build/DSA_brute_force_tests examples
PASS: brute_force_6.txt, V=6, E=8, combinations=56, spanning_trees=30, brute_weight=11, Kruskal_off=11, Kruskal_on=11
One minimum tree: 0-2(3) 1-2(1) 1-3(2) 3-4(2) 4-5(3)
PASS: brute_force_7.txt, V=7, E=10, combinations=210, spanning_trees=79, brute_weight=12, Kruskal_off=12, Kruskal_on=12
One minimum tree: 0-2(3) 1-2(1) 1-3(2) 3-4(2) 4-5(3) 5-6(1)
PASS: brute_force_8.txt, V=8, E=12, combinations=792, spanning_trees=207, brute_weight=14, Kruskal_off=14, Kruskal_on=14
One minimum tree: 0-2(3) 1-2(1) 1-3(2) 3-4(2) 4-5(3) 5-6(1) 6-7(2)
PASS: 3 fixed fixtures (6..8 vertices) and 100 random graphs (Kruskal off/on, PrimHeap, PrimMatrix).

$ ./build/DSA_round2_week2_tests examples/round2
PASS fixture hand_trace_6v.txt | weight=17 | comp=1 | examined(K/PH/PM)=6/18/15
PASS fixture hand_trace_6v_m2.txt | weight=21 | comp=1 | examined(K/PH/PM)=6/18/15
PASS fixture disconnected_2comp.txt | weight=22 | comp=2 | examined(K/PH/PM)=9/18/28
PASS fixture disconnected_mixed.txt | weight=19 | comp=4 | examined(K/PH/PM)=6/12/28
PASS fixture disconnected_no_edges.txt | weight=0 | comp=6 | examined(K/PH/PM)=0/0/15
PASS: Round 2 Week 2 test suite (11335 checks across DSU modes, 5 fixtures, edge cases, and 60 random graphs).
```

CLI cross-check on `examples/round2/disconnected_2comp.txt` (all three solvers return identical `Total weight: 22`, `Selected edges: 6`, `Components: 2`, while showing the expected `9 / 18 / 28` `Edges examined` counts):

```text
$ ./build/DSA --algo kruskal < examples/round2/disconnected_2comp.txt
Disconnected graph: no spanning tree.
Minimum spanning forest:
4 - 5 | weight = 1
0 - 1 | weight = 2
1 - 2 | weight = 3
2 - 3 | weight = 4
6 - 7 | weight = 5
5 - 6 | weight = 7
Selected edges: 6
Edges examined: 9
Total weight: 22
Components: 2

$ ./build/DSA --algo prim-heap < examples/round2/disconnected_2comp.txt
Algorithm: prim-heap
Disconnected graph: no spanning tree.
Minimum spanning forest:
0 - 1 | weight = 2
1 - 2 | weight = 3
2 - 3 | weight = 4
4 - 5 | weight = 1
5 - 6 | weight = 7
6 - 7 | weight = 5
Selected edges: 6
Edges examined: 18
Total weight: 22
Components: 2

$ ./build/DSA --algo prim-matrix < examples/round2/disconnected_2comp.txt
Algorithm: prim-matrix
Disconnected graph: no spanning tree.
Minimum spanning forest:
0 - 1 | weight = 2
1 - 2 | weight = 3
2 - 3 | weight = 4
4 - 5 | weight = 1
5 - 6 | weight = 7
6 - 7 | weight = 5
Selected edges: 6
Edges examined: 28
Total weight: 22
Components: 2
```

---

## 5. Week 2 Syllabus Linkage (Appendix A — Project #21)

Per Appendix A of the course rubric, Project #21 maps to **Graphs; Greedy; Sorting** (concepts: *disjoint sets, union by rank, path compression, MST*), plus supporting topics exercised by our Week 2 Prim and generator implementations:

| Syllabus Topic | Course Concepts Applied in Week 2 | Corresponding Code / Test Artifacts |
| :--- | :--- | :--- |
| **Graphs** *(Appendix A)* | Graph representations (Edge List, Adjacency List, Adjacency Matrix), Minimum Spanning Tree (**MST**) and Minimum Spanning Forest (MSF) on disconnected graphs, cycle detection | `src/Prim.{h,cpp}` (Commit #4), `src/Kruskal.cpp`, `examples/round2/disconnected_*.txt` |
| **Greedy Algorithms** *(Appendix A)* | Greedy choice via the Cut Property across both edge-centric Kruskal and vertex-growing Prim; loop invariants proving each accepted edge is safe | `src/Kruskal.cpp`, `src/Prim.cpp`, cross-validation in `tests/brute_force_test.cpp` & `tests/round2_week2_test.cpp` (Commit #5), Section 3.2–3.3 |
| **Sorting (L3–L4)** *(Appendix A)* | Deterministic comparison-based edge sorting in $O(E \log E)$ (`Kruskal::sortEdges`) and separating `is_sorted()` verification out of the timed Union-Find pass | `src/Kruskal.{h,cpp}`, `src/benchmark.cpp` (Commit #2) |
| **Disjoint Sets (Union-Find)** *(Appendix A concepts)* | **Disjoint sets**, **union by rank** (`rank[]`), union by size (`setSize[]`), iterative **path compression**, unbalanced Naive baseline, and pointer-hop counting for $O(\alpha(n))$ | `src/UnionFind.{h,cpp}` (Commit #1), `testUnionFindModes()` in `tests/round2_week2_test.cpp` |
| **Heaps / Priority Queues** *(supporting)* | Binary Min-Heap (`std::priority_queue` with `std::greater<HeapItem>`) using lazy deletion to achieve $O((V + E)\log V)$ | `Prim::solveHeapFromAdjacency()` in `src/Prim.cpp` (Commit #4) |
| **Hashing / Set Lookup** *(supporting)* | Replacing $O(\log E)$ balanced BST (`std::set`) with $O(1)$ average-case hash table (`std::unordered_set<uint64_t>`) for duplicate-edge rejection | `src/GraphGenerator.cpp` (Commit #3) |
| **Complexity Analysis (L2)** *(supporting)* | Deriving $O(E \log E)$ vs. $O((V + E)\log V)$ vs. $O(V^2)$, counting `edgesExamined`, and isolating measured work (`solveSortedUnchecked`) from $O(E)$ pre-checks | `src/MSTResult.h`, `src/benchmark.cpp` (Commit #2), Section 3.1 |

---

## 6. Individual AI Log — Week 2

### 6.1. Member 1 — Nguyễn Võ Đăng Trình (`25110067`)

| # | Tool & Date | Prompt Summary | AI Output Summary | Verification Method | AI Error / Weakness & Student Modification |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 | Gemini (`2026-12-16`) | Asked AI to review my draft `Prim::solveHeap` and `Prim::solveMatrix` logic for edge cases involving parallel edges, self-loops, disconnected components (MSF), and extreme 32-bit `INT_MAX` weights. | Warned that using `INT_MAX` as the missing-edge sentinel in the adjacency matrix collides with valid edges of weight `2147483647`, and recommended storing `long long` initialized to `LLONG_MAX` plus deterministic tie-breaking in the heap comparator. | Refactored `Prim::AdjacencyMatrix` to `std::vector<long long>` with `LLONG_MAX`, kept minimum parallel weights, and cross-checked `PrimHeap` and `PrimMatrix` against `Kruskal` on all 5 `examples/round2/` fixtures and `INT_MIN`/`INT_MAX` cases. | The review note did not guard against oversized `V x V` matrix allocations and omitted `#include <functional>` for `std::greater`. I added `MAX_MATRIX_VERTICES = 15000`, included `<functional>` and `<cstddef>` explicitly, and verified disconnected graphs produce the exact same `componentCount` as Kruskal. |
| 2 | Gemini (`2026-12-17`) | Asked for a checklist of tricky test scenarios to cross-validate `Kruskal`, `PrimHeap`, and `PrimMatrix`, and checked clean patterns for adding `--algo` flags to `src/main.cpp` without breaking Round 1's stdin workflow. | Suggested defaulting to `kruskal` when no flags are passed, covering empty, singleton-loop, disconnected, and dense graphs, and comparing results across solvers. | Implemented `--algo` (`kruskal`, `prim-heap`, `prim-matrix`) in `src/main.cpp`, extended `tests/brute_force_test.cpp`, wrote `tests/round2_week2_test.cpp`, and ran all 5 CTest suites (`11,335` checks in the Week 2 suite) plus CLI runs on `disconnected_2comp.txt`. | The test checklist only checked `totalWeight` equality rather than validating the selected edges as an acyclic spanning forest, and missed `<algorithm>`/`<string>` headers needed for strict C++11 builds. I wrote `verifyForestValidity()` to check acyclicity, `V - componentCount` edges, and weight sums on every random trial, added the missing headers, and updated the summary line in `tests/brute_force_test.cpp`. |

### 6.2. Member 2 — Trần Hải Nam (`25110045`)

| # | Tool & Date | Prompt Summary | AI Output Summary | Verification Method | AI Error / Weakness & Student Modification |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 | Gemini (`2026-12-16`) | Asked for advice on extending my `UnionFind` class with `Union by Rank` and a `Naive` mode using default constructor parameters so existing Round 1 tests and the Windows GUI keep compiling without changes. | Suggested adding an `enum class UnionMode` with `UnionMode::ByRank` as the default parameter and tracking traversal steps via a member counter in `findRoot()`. | Implemented `UnionMode`, `rank[]`, and `totalFindHops` in `src/UnionFind.{h,cpp}`, inspected call sites in `src/gui/` and `tests/`, and compiled with `-std=c++11 -O2 -Wall -Wextra -Werror`. | The suggested merge snippet incremented `rank[]` even when attaching a lower-rank tree under a higher-rank root and omitted `setSize[]` updates in `ByRank` mode. I fixed the rank condition (`rank[firstRoot] == rank[secondRoot]`), kept `setSize[]` consistent across modes, and verified rank transitions with unit tests. |
| 2 | Gemini (`2026-12-17`) | Asked about faster C++11 ways to deduplicate undirected edges in `GraphGenerator.cpp` instead of `std::set<std::pair<int, int>>`, and had AI review my timing loop in `src/benchmark.cpp` for hidden overhead. | Recommended packing `(u, v)` into a `uint64_t` key for `std::unordered_set<uint64_t>` and pointed out that `solveSorted()` was still running `validate()` and `is_sorted()` inside the timed pass. | Implemented `packEdgeKey()`, added `Kruskal::solveSortedUnchecked()`, timed graph generation at $V = 100{,}000,\ E = 500{,}000$ (< 200 ms), and ran `DSA_tests`, `DSA_week2_tests`, `DSA_week3_tests`, and `DSA_benchmark`. | AI suggested `seen.reserve(options.edges * 2)` (doubling bucket memory unnecessarily) and missed that raising `MAX_EDGES` to `20,000,000` breaks the old `2000001` rejection check in `tests/week2_test.cpp`. I changed it to `seen.reserve(options.edges)`, added a zero-division guard for `pass_speedup` in `benchmark.cpp`, and updated `tests/week2_test.cpp` to `20000001`. |

---

## 7. Plan for Week 3

1. Extend `src/benchmark.cpp` to compare **Kruskal vs. Prim (Heap) vs. Prim (Matrix)** across $n \in \{1{,}000;\ 10{,}000;\ 100{,}000\}$ in sparse and dense regimes (median of $\ge 5$ runs, exporting CSV) and find the exact density crossover point.
2. Extend `src/find_benchmark.cpp` to run interleaved `unite`/`find` sequences across *Naive*, *Union by Rank only*, and *Union by Rank + Path Compression* using average pointer hops (`totalFindHops`) to verify Tarjan's $O(\alpha(n))$ bound experimentally.
3. Build the real-world Vietnam cities minimum-cost network dataset and write the formal Cut Property / Exchange Argument correctness proof for Kruskal's algorithm.
