# Week 1 Report: Understand & Plan

* **Course:** Data Structures and Algorithms (`DASA240179E_01FIE`)
* **Instructor:** Huỳnh Xuân Phụng
* **Project (#21):** Minimum Spanning Tree with Union-Find (Kruskal's Algorithm) — Final Round
* **Team Members (Round 2):**
  * Member 1: Nguyễn Võ Đăng Trình — Student ID: `25110067`
  * Member 2: Trần Hải Nam — Student ID: `25110045`
* **Submission Date:** `2026-12-11`
* **Team Repository (Week 1 State):** https://github.com/HaiNamTran112/DSAKruskal
* **Week 1 Release Tag:** `week1`
* **Inherited Round 1 Codebase (Baseline):** Round 1 Team (`25110051`, `25110061`) — https://github.com/phuck3a222-jpg/DSA-Kruskal-UnionFind--25110051---25110061

---

## PART 1: SHARED SECTION (GROUP PROGRESS & PLAN)

### 1.1. Round 1 Continuation Summary & Codebase Audit
This final-round project builds directly on the C++11 (CMake) codebase completed in Round 1 (`25110051`, `25110061`). After auditing the existing source files, we identified what is already in place and what needs to be modified or added:

* **Completed in Round 1:**
  * Core data structures: `src/Edge.h`, `src/Graph.h`, `src/MSTResult.h`.
  * Kruskal and Union-Find: `src/Kruskal.{h,cpp}` (deterministic edge sorting by `(weight, from, to)`, early termination at `V - 1` edges) and `src/UnionFind.{h,cpp}` (iterative two-pass path compression, avoiding recursion stack overflow).
  * Graph I/O, generator, and initial benchmarks: `src/GraphInput.{h,cpp}`, `src/GraphGenerator.{h,cpp}`, `src/benchmark.cpp`, `src/find_benchmark.cpp`, and CLI driver `src/main.cpp`.
  * Windows GUI visualization (GDI+): `src/gui/GraphView.{h,cpp}`, `src/gui/VertexLabels.{h,cpp}`, `src/gui/main.cpp` (isolated under `if(WIN32 AND DSA_BUILD_GUI)` in `CMakeLists.txt`).
  * Existing tests: `tests/test.cpp`, `tests/week2_test.cpp`, `tests/week3_test.cpp`, `tests/brute_force_test.cpp`.

* **Key findings from auditing the Round 1 code:**
  1. `src/UnionFind.cpp` actually implements **Union by Size** (`setSize[]`) with Path Compression, rather than Union by Rank as briefly stated in the project prompt. Both heuristics yield the same Tarjan $O(\alpha(n))$ amortized bound; we document this explicitly and align our manual traces with `setSize[]` so the report matches the code.
  2. `src/Kruskal.cpp` already supports Minimum Spanning Forest output (`componentCount`, `hasSpanningTree`). However, `solveSorted()` calls `GraphInput::validate()` and `std::is_sorted()` inside the timed benchmark region—this needs to be separated out so the Union-Find pass timing is accurate, and we need to add an `edgesExamined` counter to `MSTResult`.
  3. `src/GraphInput.h` enforces a hard cap of `MAX_EDGES = 2,000,000`, and `src/GraphGenerator.cpp` uses `std::set<std::pair<int, int>>` for duplicate-edge prevention. Both must be updated in Weeks 2–3 to support dense and large-scale benchmarks at $n = 10{,}000$ and $100{,}000$.
  4. `src/find_benchmark.cpp` currently executes 1,000,000 `findRoot()` queries on a pre-built tree (so path compression flattens the tree early and subsequent queries only hit depth-1 nodes). In Week 3, we will extend it to interleaved `unite`/`find` sequences and count average pointer hops per `findRoot()` to properly test Tarjan's bound.

* **New Round 2 requirements to complete over 4 weeks:**
  1. Write a correctness proof of Kruskal's algorithm using the **Cut Property / Exchange Argument** in our own words.
  2. Build **Prim's algorithm** using a Binary Heap with an Adjacency List for sparse graphs, and an Adjacency Matrix for dense graphs. Compare the runtime and the number of `edgesExamined` on the same test cases.
  3. Add support for **disconnected graphs** that produce a Minimum Spanning Forest. Test this with at least three specially built disconnected input graphs for both Kruskal and Prim.
  4. Run benchmarks for $n \in \{1{,}000;\ 10{,}000;\ 100{,}000\}$, covering both sparse and dense graph regimes. Report the median wall-clock time from at least five executions and find the point where Kruskal and Prim swap performance ranks.
  5. Study Tarjan's Union-Find analysis (1975) and TAOCP. Carry out an experiment to confirm the quantitative claim that the inverse-Ackermann function $\alpha(n)$ bounds the amortized operation cost.
  6. Use an MST to solve a real-world problem: design a minimum-cost network connecting a set of cities using a weighted distance matrix, document the input data, and explain the meaning of the output.

### 1.2. Problem Restatement (In Our Own Words)
The problem is to find a **Minimum Spanning Forest (MSF)** in an undirected weighted graph $G = (V, E, w)$. The graph has integer weights and vertices numbered from $0$ to $V - 1$. An MSF is a cycle-free subset of edges that joins all vertices inside each connected component with the smallest possible total weight. If the graph is connected, the MSF becomes a single Minimum Spanning Tree (MST) containing $V - 1$ edges.

Building on the Kruskal solution from Round 1, this final round addresses four main questions:
1. Why does Kruskal's greedy rule always give an optimal MST or MSF?
2. When we run Kruskal and Prim on the same data while scaling vertex count up to $n = 100{,}000$ and increasing edge density, at what point do they swap which one is faster and why does this happen?
3. In practice, how slowly does the number of pointer steps taken by `UnionFind::findRoot()` grow, and does it match Tarjan's theoretical $O(\alpha(n))$ limit?
4. How can an MST be used to model and interpret a real minimum-cost network connecting a set of cities?

### 1.3. Chosen Approach & Data Structures
| Component | Planned Data Structure / Algorithm | Justification |
| :--- | :--- | :--- |
| **Kruskal (`src/Kruskal.cpp`)** | Edge List (`std::vector<Edge>`) + `std::sort` + `UnionFind` (Union by Size + Path Compression) | Kruskal reads edges in ascending weight order, which is cache-friendly when sorted as a contiguous vector. Union-Find with size and path compression checks cycles in amortized $O(\alpha(V))$ instead of $O(V)$. |
| **Prim — Sparse (`src/Prim.cpp`)** | Adjacency List + Binary Min-Heap (`std::priority_queue` with lazy deletion) | For sparse graphs ($E \approx cV$), an adjacency list uses $O(V + E)$ memory and the heap gives $O(\log V)$ operations, totaling $O((V + E)\log V)$. Lazy deletion keeps the code simple without needing a custom indexed heap. |
| **Prim — Dense (`src/Prim.cpp`)** | Adjacency Matrix (`V x V`) + linear scan over `minEdge[V]` | For dense graphs ($E = \Theta(V^2)$), a matrix lets Prim run in $O(V^2)$. It avoids the $\log V$ overhead of sorting all edges, which costs $O(V^2 \log V)$ for Kruskal. |
| **Disconnected Graphs (MSF)** | Kruskal scans all edges (stopping early only if $V - 1$ edges are chosen); Prim loops over all vertices, starting a run whenever a vertex is unvisited | Ensures both algorithms handle graphs with $k \ge 1$ components and return exactly $V - k$ edges with identical total weight. |
| **Tarjan Experiment (`src/find_benchmark.cpp`)** | Add a toggle for Union by Size and a pointer-hop counter inside `findRoot()` | Lets us directly compare three DSU variants (*Naive*, *Union by Size only*, *Union by Size + Path Compression*) on interleaved operations from $n = 10^3$ to $10^5$. |
| **Real-World Application** | Minimum-Cost Network Design over a distance matrix of 10–12 Vietnamese cities (distances rounded to integer km) | Preserves the existing `int weight` contract in `Edge.h` (no breaking changes to GUI or legacy tests), is easy to verify geographically, and can be visualized directly in `DSA_gui`. |

### 1.4. Test Plan
All test files follow the strict contract of `GraphInput::read()`: 0-based vertex IDs (`0..V-1`), header line `V E`, followed by exactly `E` lines of `from to weight` integers with no trailing comments. All 5 starter fixtures under `examples/round2/` have been verified against the Round 1 CLI executable (`src/main.cpp`).

1. **Hand-Traceable Verification (Week 2):**
   * `examples/round2/hand_trace_6v.txt`: 6 vertices, 9 edges (traced in Section 2.1). Verified with Round 1 Kruskal: 5 edges, `totalWeight = 17`, `componentCount = 1`.
   * `examples/round2/hand_trace_6v_m2.txt`: 6 vertices, 9 edges (traced in Section 3.1). Verified with Round 1 Kruskal: 5 edges, `totalWeight = 21`, `componentCount = 1`.
2. **Constructed Disconnected Graphs ($\ge 3$ tests in `examples/round2/`):**
   * `disconnected_2comp.txt` (8 vertices, 9 edges — two separate components, each containing cycles): verified 6 MSF edges, `totalWeight = 22`, `componentCount = 2`.
   * `disconnected_mixed.txt` (8 vertices, 6 edges — one 4-vertex component, one 2-vertex pair, and two isolated vertices): verified 4 MSF edges, `totalWeight = 19`, `componentCount = 4`.
   * `disconnected_no_edges.txt` (6 vertices, 0 edges): verified 0 MSF edges, `totalWeight = 0`, `componentCount = 6`.
3. **Edge & Adversarial Cases (reusing and extending `examples/week2/`):**
   * Empty graph ($V = 0, E = 0$), single vertex (`single_vertex.txt`), all-equal weights (`equal_weights.txt`), negative weights / parallel edges / self-loops (`negative_parallel_loops.txt`).
   * Adversarial chain-union workload (creating a chain of depth $n - 1$ in Naive DSU) to contrast unoptimized vs. optimized Union-Find.
4. **Oracle Cross-Checking (Weeks 2–3):**
   * Extend `tests/brute_force_test.cpp` (exact enumeration on $n \le 8$) to validate Prim as well.
   * Run 50 random graphs ($n \in [10, 200]$, both connected and disconnected) asserting identical `totalWeight` and `componentCount` across `Kruskal`, `PrimHeap`, and `PrimMatrix`.
5. **Large-Scale Benchmark & Hardware Limits ($n = 1{,}000;\ 10{,}000;\ 100{,}000$ — Week 3):**
   * **Sparse regime:** $E = 2V$ and $E = 5V$ across all three vertex scales.
   * **Dense regime & crossover:** At $n = 1{,}000$ (plus auxiliary sizes $n = 2{,}000;\ 3{,}000$), sweep density $p \in \{0.05, 0.1, 0.25, 0.5, 0.8\}$ ($E \approx p \cdot \frac{n(n-1)}{2}$) to locate the crossover between Kruskal, Prim Heap, and Prim Matrix. At $n = 10{,}000$ and $100{,}000$, a complete graph at $n = 10^5$ has $\approx 5 \times 10^9$ edges ($> 40\text{–}60\text{ GB}$ RAM, infeasible on personal hardware), so we scale average degree progressively within RAM limits ($E = 10V, 50V, 100V$) and explicitly document the $O(V^2)$ memory constraint.
   * **Measurement protocol:** Use `std::chrono::steady_clock`, exclude graph generation/copying from timing, run 1 warm-up plus at least 5 timed runs (or 9 as in Round 1), report **median** wall-clock time, and log `edgesExamined`.

### 1.5. Syllabus Mapping (Appendix A — Project #21)
| Syllabus Topic | Core Concepts Demonstrated | Application in Project |
| :--- | :--- | :--- |
| **Graphs** | Graph representations (Edge List, Adjacency List, Adjacency Matrix), MST/MSF, cycles, connected components | `src/Graph.h`, `src/Kruskal.cpp`, `src/Prim.cpp`, disconnected graph test suite |
| **Greedy Algorithms** | Greedy choice, Cut Property, Exchange Argument | Kruskal, Prim, and formal correctness proof in the report |
| **Sorting (L3–L4)** | Comparison-based sorting in $O(E \log E)$ | `Kruskal::sortEdges()` — primary bottleneck in dense graphs |
| **Disjoint Sets (Union-Find)** | Disjoint sets, Union by Size / Rank, Path Compression, Tarjan's $O(\alpha(n))$ bound | `src/UnionFind.{h,cpp}` and empirical verification in `src/find_benchmark.cpp` |
| **Heaps / Priority Queues** *(extended)* | Binary Min-Heap with `push` / `extract-min` in $O(\log V)$ | `src/Prim.cpp` (sparse-graph variant) |
| **Complexity Analysis (L2)** | Asymptotic analysis of $O(E \log E)$, $O((V + E)\log V)$, $O(V^2)$ compared with empirical scaling | Complexity section and crossover analysis from `src/benchmark.cpp` |

---

## PART 2: INDIVIDUAL TEACH-BACK — MEMBER 1 (Nguyễn Võ Đăng Trình — `25110067`)

### 2.1. Manually Traced Small Example (6 Vertices, 9 Edges)
* **Input Graph (`examples/round2/hand_trace_6v.txt`):** Vertex set $V = \{0, 1, 2, 3, 4, 5\}$ ($n = 6$). Nine edges sorted by `compareEdges(weight, from, to)`:
  $$(0,1,1),\ (2,3,2),\ (0,2,3),\ (1,3,4),\ (4,5,5),\ (2,4,6),\ (1,2,7),\ (3,5,8),\ (0,5,9)$$
* **Initial State (matching `src/UnionFind.cpp`):** `parent = [0,1,2,3,4,5]`, `setSize = [1,1,1,1,1,1]`, `componentCount = 6`, `totalWeight = 0`.
  *(Code rule: if `setSize[firstRoot] < setSize[secondRoot]`, the roots are swapped; then `parent[secondRoot] = firstRoot` and `setSize[firstRoot] += setSize[secondRoot]`.)*

#### Graph & MST Visualization (Mermaid — Machine-Readable)
```mermaid
flowchart LR
    v0((0)) ===|"1 (S1: MST)"| v1((1))
    v2((2)) ===|"2 (S2: MST)"| v3((3))
    v0 ===|"3 (S3: MST)"| v2
    v1 -.-|"4 (S4: X cycle)"| v3
    v4((4)) ===|"5 (S5: MST)"| v5((5))
    v2 ===|"6 (S6: MST)"| v4
    v1 -.-|"7 (skip)"| v2
    v3 -.-|"8 (skip)"| v5
    v0 -.-|"9 (skip)"| v5
```

#### Union-Find Tree Snapshots (Mermaid — Showing Path Compression & Union by Size)
```mermaid
flowchart BT
    subgraph S3["2a. After Step 3: unite(0, 2)"]
        a1((1)) --> a0(("0 (size=4)"))
        a2((2)) --> a0
        a3((3)) --> a2
        a4(("4 (size=1)"))
        a5(("5 (size=1)"))
    end

    subgraph S4["2b. Step 4: (1,3) triggers Path Compression"]
        b1((1)) --> b0(("0 (size=4)"))
        b2((2)) --> b0
        b3((3)) ==>|"parent[3] = 0"| b0
        b4(("4 (size=1)"))
        b5(("5 (size=1)"))
    end

    subgraph S6["2c. After Step 6: unite(2, 4) — Final Tree"]
        c1((1)) --> c0(("0 (size=6)"))
        c2((2)) --> c0
        c3((3)) --> c0
        c4((4)) ==>|"size 4 > 2"| c0
        c5((5)) --> c4
    end

    style b3 fill:#fef3c7,stroke:#d97706,stroke-width:2px
    style c0 fill:#dcfce7,stroke:#059669,stroke-width:2px
```

#### Step-by-Step Kruskal Trace Table
| Step | Edge $(u,v,w)$ | `findRoot(u)`, `findRoot(v)` | `unite()` Result | Updated `parent[]` & `setSize[]` | MST State (`total`, `comp`) |
| :---: | :---: | :---: | :--- | :--- | :--- |
| 1 | $(0, 1, 1)$ | $0,\ 1$ | **true** ($1 = 1$) | `parent[1]=0`, `setSize[0]=2` | $\{(0,1)\}$ (`1`, 5) |
| 2 | $(2, 3, 2)$ | $2,\ 3$ | **true** ($1 = 1$) | `parent[3]=2`, `setSize[2]=2` | $\{(0,1),(2,3)\}$ (`3`, 4) |
| 3 | $(0, 2, 3)$ | $0,\ 2$ | **true** ($2 = 2$) | `parent[2]=0`, `setSize[0]=4` | Add $(0,2)$ (`6`, 3) |
| 4 | $(1, 3, 4)$ | $0,\ 0$ | **false** (cycle) | **Path Compression:** `findRoot(3)` traverses $3 \to 2 \to 0$, sets `parent[3]=0` | Unchanged (`6`, 3) |
| 5 | $(4, 5, 5)$ | $4,\ 5$ | **true** ($1 = 1$) | `parent[5]=4`, `setSize[4]=2` | Add $(4,5)$ (`11`, 2) |
| 6 | $(2, 4, 6)$ | $0,\ 4$ | **true** ($4 > 2$) | `parent[4]=0`, `setSize[0]=6` | Add $(2,4)$ (`17`, 1) — **5 edges reached, `break`!** |

* **Edges examined:** 6 out of 9 edges were examined; edges with weights 7, 8, and 9 were skipped via early exit.
* **Cross-check with Prim (starting from vertex `0`):** Edges added in sequence: $(0,1,1) \to (0,2,3) \to (2,3,2) \to (2,4,6) \to (4,5,5)$. The total weight is $17$, matching Kruskal.

### 2.2. Why the Chosen Structures Fit & Required Syllabus Topics (Own-Words Teach-Back)
* **Why Union-Find fits Kruskal:** In Step 4, checking if edge $(1,3)$ creates a cycle simply checks whether vertices `1` and `3` share the same component root. Using DFS or BFS on the growing forest for every edge would take $O(E \cdot V)$. By combining **Union by Size** (e.g., Step 6 attaches the two-node tree under the four-node root, keeping tree height bounded by $\lfloor \log_2 V \rfloor$) with **Path Compression** (Step 4 links `parent[3] = 0` directly), cycle checks drop to nearly $O(1)$ per edge.
* **Why Prim is needed for comparison:** The main cost of Kruskal on a dense graph is sorting all $E$ edges upfront ($O(E \log E)$). When the graph is dense ($E \approx V^2$), matrix-based Prim only tracks the cheapest edge entering each unvisited vertex in $O(V^2)$ time. This eliminates the $\log E$ factor and lets Prim beat Kruskal past the crossover point.
* **Syllabus topics needed:** Graphs, Greedy Algorithms, Sorting, Disjoint Sets (Union-Find), Priority Queues / Binary Heap, and Complexity Analysis.

### 2.3. Individual AI Log — Week 1
| # | Tool & Date | Prompt Summary | AI Output Summary | Verification Method | AI Error / Weakness & Student Modification |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 | Gemini (`2026-12-11`) | Provided the Round 2 brief, `rubric.pdf`, and Round 1 source files (`UnionFind.cpp`, `Kruskal.cpp`, `GraphInput.h`, `GraphGenerator.cpp`, `benchmark.cpp`, `find_benchmark.cpp`, `main.cpp`) to audit gaps and draft the Week 1 plan. | Identified issues in the Round 1 code: `UnionFind.cpp` uses `setSize[]`, `GraphInput.h` caps `MAX_EDGES` at 2,000,000, `solveSorted` runs `is_sorted` inside benchmark timing, and `std::set` in `GraphGenerator.cpp` is memory-heavy. | Opened every `src/*.cpp` and `src/*.h` file line by line; traced the 6-vertex graph step by step, compiled `src/main.cpp`, and compared outputs against Prim and our trace table. | Before inspecting the individual source files, AI assumed the code used **Union by Rank (`rank[]`)** based on the prompt summary and built the first trace table with `rank[]`. After reading `src/UnionFind.cpp`, I saw the real method was **Union by Size (`setSize[]`)** and updated the audit and trace table accordingly. |
| 2 | Gemini (`2026-12-11`) | Requested a structured `reports/WEEK1_REPORT.md` aligned with rubric criteria A1–A5 and Appendix A, plus starter `.txt` test inputs and embedded Mermaid diagrams for Round 2. | Produced the report draft, 5 `.txt` test files, and embedded Mermaid diagrams (replacing handwritten photos so diagrams remain clear and machine-readable per instructor guidance). | Checked all metadata against the rubric, verified `GraphInput::read()` rules, ran all 5 fixtures through the Round 1 CLI (`17`, `21`, `22`, `19`, `0`), and verified every Mermaid edge and pointer arrow against the trace table. | AI mistakenly used the Round 1 team's student IDs (`25110051`, `25110061`) and repository URL as our Round 2 team metadata. I caught this error, separated our Round 2 team info (`25110067`, `25110045`, `DSAKruskal`) from the inherited baseline citation, and switched the visual trace to native Mermaid diagrams so automated grading tools can parse them directly. |

---

## PART 3: INDIVIDUAL TEACH-BACK — MEMBER 2 (Trần Hải Nam — `25110045`)

### 3.1. Manually Traced Small Example (6 Vertices, 9 Edges)
* **Input Graph (`examples/round2/hand_trace_6v_m2.txt`):** The vertex set is $V = \{0, 1, 2, 3, 4, 5\}$ ($n = 6$). Nine edges arranged in ascending order by `compareEdges(weight, from, to)`:
  $$(2,3,2),\ (4,5,3),\ (2,4,4),\ (0,1,5),\ (3,5,6),\ (1,4,7),\ (0,2,8),\ (1,3,9),\ (0,5,10)$$
* **Initial State (matching `src/UnionFind.cpp`):** `parent = [0,1,2,3,4,5]`, `setSize = [1,1,1,1,1,1]`, `componentCount = 6`, `totalWeight = 0`.

#### Graph & MST Visualization (Mermaid — Machine-Readable)
```mermaid
flowchart LR
    u2((2)) ===|"2 (S1: MST)"| u3((3))
    u4((4)) ===|"3 (S2: MST)"| u5((5))
    u2 ===|"4 (S3: MST)"| u4
    u0((0)) ===|"5 (S4: MST)"| u1((1))
    u3 -.-|"6 (S5: X cycle)"| u5
    u1 ===|"7 (S6: MST)"| u4
    u0 -.-|"8 (skip)"| u2
    u1 -.-|"9 (skip)"| u3
    u0 -.-|"10 (skip)"| u5
```

#### Union-Find Tree Snapshots (Mermaid — Showing Path Compression & Root Swap)
```mermaid
flowchart BT
    subgraph M4["2a. After Step 4: (2,4) & (0,1)"]
        d3((3)) --> d2(("2 (size=4)"))
        d4((4)) --> d2
        d5((5)) --> d4
        d1((1)) --> d0(("0 (size=2)"))
    end

    subgraph M5["2b. Step 5: (3,5) triggers Path Compression"]
        e3((3)) --> e2(("2 (size=4)"))
        e4((4)) --> e2
        e5((5)) ==>|"parent[5] = 2"| e2
        e1((1)) --> e0(("0 (size=2)"))
    end

    subgraph M6["2c. Step 6: (1,4) triggers SWAP — Final Tree"]
        f3((3)) --> f2(("2 (size=6)"))
        f4((4)) --> f2
        f5((5)) --> f2
        f0((0)) ==>|"size 2 < 4: SWAP"| f2
        f1((1)) --> f0
    end

    style e5 fill:#fef3c7,stroke:#d97706,stroke-width:2px
    style f2 fill:#dcfce7,stroke:#059669,stroke-width:2px
```

#### Step-by-Step Kruskal Trace Table
| Step | Edge $(u,v,w)$ | `findRoot(u)`, `findRoot(v)` | `unite()` Result | Updated `parent[]` & `setSize[]` | MST State (`total`, `comp`) |
| :---: | :---: | :---: | :--- | :--- | :--- |
| 1 | $(2, 3, 2)$ | $2,\ 3$ | **true** ($1 = 1$) | `parent[3]=2`, `setSize[2]=2` | $\{(2,3)\}$ (`2`, 5) |
| 2 | $(4, 5, 3)$ | $4,\ 5$ | **true** ($1 = 1$) | `parent[5]=4`, `setSize[4]=2` | $\{(2,3),(4,5)\}$ (`5`, 4) |
| 3 | $(2, 4, 4)$ | $2,\ 4$ | **true** ($2 = 2$) | `parent[4]=2`, `setSize[2]=4` | Add $(2,4)$ (`9`, 3) |
| 4 | $(0, 1, 5)$ | $0,\ 1$ | **true** ($1 = 1$) | `parent[1]=0`, `setSize[0]=2` | Add $(0,1)$ (`14`, 2) |
| 5 | $(3, 5, 6)$ | $2,\ 2$ | **false** (cycle) | **Path Compression:** `findRoot(5)` traverses $5 \to 4 \to 2$, sets `parent[5]=2` | Unchanged (`14`, 2) |
| 6 | $(1, 4, 7)$ | $0,\ 2$ | **true** ($2 < 4$ → **swap**) | Swaps smaller root under larger: `parent[0]=2`, `setSize[2]=6` | Add $(1,4)$ (`21`, 1) — **5 edges reached, `break`!** |

* **Edges examined:** 6 out of 9 edges were processed; edges with weights 8, 9, and 10 were skipped because the algorithm stopped early.
* **Cross-check with Prim (starting from vertex `0`):** Edges added in sequence: $(0,1,5) \to (1,4,7) \to (4,5,3) \to (2,4,4) \to (2,3,2)$. The total weight is $21$, matching Kruskal.

### 3.2. Why the Chosen Structures Fit & Required Syllabus Topics (Own-Words Teach-Back)
* **How Union by Size and Path Compression work together:** At Step 6, the set $\{0,1\}$ (size 2) merges with $\{2,3,4,5\}$ (size 4). `unite()` swaps the roots so the smaller tree (`0`) attaches under the larger root (`2`). Because a node's depth only grows when its set size at least doubles, tree height stays bounded by $\log_2 V$. With Path Compression at Step 5 (`parent[5]` set directly to `2`), future `findRoot` calls run in almost constant time.
* **Why we need two Prim variants:** When the graph is sparse ($E \ll V^2$), an adjacency list paired with a binary min-heap avoids $O(V^2)$ memory overhead and runs in $O((V + E)\log V)$. When the graph is dense ($E \approx V^2$), an adjacency matrix eliminates heap work and runs in $O(V^2)$, beating Kruskal's $O(E \log E)$ sorting step.
* **Syllabus topics needed:** Graphs (representations, minimum spanning tree / forest, connectivity), Sorting, Greedy Algorithms (Cut Property), Disjoint Sets (Union-Find), Priority Queues / Binary Heap, and Complexity Analysis.

### 3.3. Individual AI Log — Week 1
| # | Tool & Date | Prompt Summary | AI Output Summary | Verification Method | AI Error / Weakness & Student Modification |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 | Gemini (`2026-12-10`) | Requested a 6-vertex example graph for tracing Kruskal and Prim that covers all branches of `src/UnionFind.cpp`, plus embedded Mermaid diagrams of the verified trace. | Suggested a 6-vertex, 9-edge graph, compared edge selection order between Kruskal and Prim, and drafted Mermaid diagrams matching the verified steps. | Traced `parent[]` and `setSize[]` step by step against `UnionFind.cpp`, verified total weight `= 21` with Prim from vertex `0`, and confirmed the CLI output on `hand_trace_6v_m2.txt`. | In the first example AI suggested, the smaller set always appeared as the right argument, so the `swap` branch in `UnionFind::unite()` never executed. I adjusted weights on edges `(0,1,5)` and `(1,4,7)` so Step 6 hits `setSize[0] = 2 < setSize[2] = 4`, exercising the swap, path compression, and cycle rejection branches. |
| 2 | ChatGPT (`2026-12-11`) | Requested a design for Prim's algorithm using a heap and adjacency matrix so its output matches `MSTResult` on disconnected graphs. | Provided pseudocode running `std::priority_queue` from vertex `0` and returning an error flag if fewer than `V` vertices are visited. | Checked against Requirement 3 of the brief (must return a Minimum Spanning Forest) and inspected `MSTResult` in `src/MSTResult.h` (`componentCount`, `hasSpanningTree`). | AI stopped Prim after the first connected component and treated disconnection as an error. I revised the Week 1–2 design by wrapping Prim in an outer loop over all unvisited vertices (`!visited[s]`), ensuring Prim returns a complete MSF with the same `componentCount` as Kruskal. |
