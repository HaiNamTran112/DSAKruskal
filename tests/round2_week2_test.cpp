#include "GraphGenerator.h"
#include "GraphInput.h"
#include "Kruskal.h"
#include "Prim.h"
#include "UnionFind.h"
#include <algorithm>
#include <climits>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
int totalChecks = 0;

void check(bool condition, const std::string& label) {
    ++totalChecks;
    if (!condition) {
        throw std::runtime_error("Check failed: " + label);
    }
}

void verifyForestValidity(const Graph& graph, const MSTResult& result, const std::string& tag) {
    check(result.edges.size() == static_cast<std::size_t>(graph.vertexCount - result.componentCount),
          tag + ": edge count must equal V - componentCount");
    check(result.hasSpanningTree == (graph.vertexCount > 0 && result.componentCount == 1),
          tag + ": hasSpanningTree flag mismatch");

    UnionFind checker(graph.vertexCount, true, UnionMode::ByRank);
    long long weightSum = 0;
    for (std::size_t i = 0; i < result.edges.size(); ++i) {
        const Edge& e = result.edges[i];
        check(checker.unite(e.from, e.to), tag + ": selected edges contain a cycle");
        weightSum += e.weight;
    }
    check(weightSum == result.totalWeight, tag + ": edge sum != totalWeight");
    check(checker.getComponentCount() == result.componentCount, tag + ": forest component count mismatch");
}

Graph loadFixture(const std::string& dir, const std::string& filename) {
    std::ifstream file(dir + "/" + filename);
    if (!file) {
        throw std::runtime_error("Cannot open fixture: " + dir + "/" + filename);
    }
    return GraphInput::read(file);
}

void testUnionFindModes() {
    // 1. Verify Union by Rank increments rank only on equal-rank merges.
    UnionFind byRank(6, true, UnionMode::ByRank);
    check(byRank.getUnionMode() == UnionMode::ByRank, "Default mode is ByRank");
    byRank.unite(0, 1); // rank[0] = 1
    check(byRank.getRank(0) == 1 && byRank.getParent(1) == 0, "ByRank equal rank increments root rank");
    byRank.unite(2, 0); // rank[2]=0 < rank[0]=1 -> 2 attaches under 0, rank[0] stays 1
    check(byRank.getParent(2) == 0 && byRank.getRank(0) == 1, "ByRank lower rank attaches under higher rank");
    byRank.unite(3, 4); // rank[3] = 1
    byRank.unite(0, 3); // rank[0] == rank[3] == 1 -> rank[0] becomes 2
    check(byRank.getRank(0) == 2 && byRank.getParent(3) == 0, "ByRank equal rank 1+1 -> 2");

    // 2. Verify Union by Size matches Week 1 hand trace (Member 2 swap branch).
    UnionFind bySize(6, true, UnionMode::BySize);
    bySize.unite(2, 3);
    bySize.unite(4, 5);
    bySize.unite(2, 4); // size[2] = 4
    bySize.unite(0, 1); // size[0] = 2
    check(!bySize.unite(3, 5), "BySize detects cycle (3,5)");
    check(bySize.getParent(5) == 2, "Path compression flattens 5 -> 2");
    check(bySize.unite(1, 4), "BySize unites (1,4)");
    check(bySize.getParent(0) == 2 && bySize.getSetSize(2) == 6, "BySize swaps smaller root 0 under larger root 2");

    // 3. Verify Naive mode builds a deep chain and records much higher find hops than ByRank+Compression.
    const int n = 500;
    UnionFind naive(n, false, UnionMode::Naive);
    UnionFind optimized(n, true, UnionMode::ByRank);
    for (int i = 1; i < n; ++i) {
        // Attach existing root (i-1) under new node i to create a chain of depth n-1 in Naive mode.
        naive.unite(i, i - 1);
        optimized.unite(i, i - 1);
    }
    naive.resetFindHops();
    optimized.resetFindHops();
    for (int q = 0; q < 200; ++q) {
        check(naive.findRoot(0) == n - 1, "Naive root matches");
        optimized.findRoot(0);
    }
    check(naive.getTotalFindHops() == static_cast<long long>(200) * (n - 1),
          "Naive chain hop count should be 200 * (n - 1)");
    check(optimized.getTotalFindHops() < 1000,
          "Optimized ByRank+Compression hop count should remain tiny");
}

void testRound2Fixtures(const std::string& round2Dir) {
    struct FixtureExpectation {
        const char* name;
        long long totalWeight;
        int components;
        std::size_t kruskalExamined;
    };

    const FixtureExpectation cases[] = {
        {"hand_trace_6v.txt", 17, 1, 6},
        {"hand_trace_6v_m2.txt", 21, 1, 6},
        {"disconnected_2comp.txt", 22, 2, 9},
        {"disconnected_mixed.txt", 19, 4, 6},
        {"disconnected_no_edges.txt", 0, 6, 0}
    };

    Kruskal kruskal;
    Prim prim;

    for (const auto& tc : cases) {
        Graph g = loadFixture(round2Dir, tc.name);

        MSTResult krRank = kruskal.solve(g, true, UnionMode::ByRank);
        MSTResult krSize = kruskal.solve(g, true, UnionMode::BySize);
        MSTResult prHeap = prim.solveHeap(g);
        MSTResult prMat = prim.solveMatrix(g);

        std::string label(tc.name);
        check(krRank.totalWeight == tc.totalWeight && krRank.componentCount == tc.components,
              label + " Kruskal(ByRank) weight/components");
        check(krRank.edgesExamined == tc.kruskalExamined,
              label + " Kruskal edgesExamined mismatch");
        check(krSize.totalWeight == tc.totalWeight && krSize.componentCount == tc.components,
              label + " Kruskal(BySize) weight/components");
        check(prHeap.totalWeight == tc.totalWeight && prHeap.componentCount == tc.components,
              label + " PrimHeap weight/components");
        check(prMat.totalWeight == tc.totalWeight && prMat.componentCount == tc.components,
              label + " PrimMatrix weight/components");

        verifyForestValidity(g, krRank, label + " Kruskal(ByRank)");
        verifyForestValidity(g, prHeap, label + " PrimHeap");
        verifyForestValidity(g, prMat, label + " PrimMatrix");

        std::cout << "PASS fixture " << tc.name
                  << " | weight=" << tc.totalWeight
                  << " | comp=" << tc.components
                  << " | examined(K/PH/PM)=" << krRank.edgesExamined
                  << "/" << prHeap.edgesExamined
                  << "/" << prMat.edgesExamined << '\n';
    }
}

void testEdgeCasesAndLimits() {
    Kruskal kruskal;
    Prim prim;

    // Empty graph
    Graph empty;
    MSTResult ke = kruskal.solve(empty);
    MSTResult phe = prim.solveHeap(empty);
    MSTResult pme = prim.solveMatrix(empty);
    check(ke.componentCount == 0 && !ke.hasSpanningTree && ke.edges.empty(), "Kruskal empty graph");
    check(phe.componentCount == 0 && !phe.hasSpanningTree && phe.edges.empty(), "PrimHeap empty graph");
    check(pme.componentCount == 0 && !pme.hasSpanningTree && pme.edges.empty(), "PrimMatrix empty graph");

    // Single vertex with negative self-loop
    Graph single;
    single.vertexCount = 1;
    single.edges = {{0, 0, -50}};
    MSTResult ks = kruskal.solve(single);
    MSTResult phs = prim.solveHeap(single);
    MSTResult pms = prim.solveMatrix(single);
    check(ks.hasSpanningTree && ks.totalWeight == 0 && ks.edges.empty(), "Kruskal singleton loop");
    check(phs.hasSpanningTree && phs.totalWeight == 0 && phs.edges.empty(), "PrimHeap singleton loop");
    check(pms.hasSpanningTree && pms.totalWeight == 0 && pms.edges.empty(), "PrimMatrix singleton loop");

    // Parallel edges, self-loops, extreme 32-bit int weights (64-bit sum)
    Graph extreme;
    extreme.vertexCount = 4;
    extreme.edges = {
        {0, 0, INT_MIN},
        {0, 1, INT_MAX},
        {0, 1, INT_MAX - 1},
        {1, 2, INT_MAX},
        {2, 3, INT_MIN}
    };
    MSTResult kx = kruskal.solve(extreme);
    MSTResult phx = prim.solveHeap(extreme);
    MSTResult pmx = prim.solveMatrix(extreme);
    const long long expectedSum = static_cast<long long>(INT_MAX - 1) +
                                  static_cast<long long>(INT_MAX) +
                                  static_cast<long long>(INT_MIN);
    check(kx.totalWeight == expectedSum && phx.totalWeight == expectedSum && pmx.totalWeight == expectedSum,
          "Extreme INT_MIN/INT_MAX weights with parallel edges");

    // Verify raised MAX_EDGES allows > 2,000,000 edges (e.g., 2,100,000 edges metadata validation)
    check(GraphInput::MAX_EDGES >= 20000000, "MAX_EDGES raised to at least 20,000,000");

    // Verify solveSortedUnchecked matches solveSorted
    Graph sorted = extreme;
    Kruskal::sortEdges(sorted);
    MSTResult checked = kruskal.solveSorted(sorted, true, UnionMode::ByRank);
    MSTResult unchecked = kruskal.solveSortedUnchecked(sorted, true, UnionMode::ByRank);
    check(checked.totalWeight == unchecked.totalWeight &&
          checked.edgesExamined == unchecked.edgesExamined &&
          checked.componentCount == unchecked.componentCount,
          "solveSortedUnchecked matches solveSorted");
}

void testRandomCrossValidation() {
    Kruskal kruskal;
    Prim prim;
    std::mt19937 rng(25110067);

    for (int trial = 0; trial < 60; ++trial) {
        const int n = 10 + static_cast<int>(rng() % 111); // 10..120 vertices
        const bool connected = (trial % 3 != 0);          // 2/3 connected, 1/3 potentially disconnected
        const int maxSimple = n * (n - 1) / 2;

        GeneratorOptions opts;
        opts.vertices = n;
        opts.connected = connected;
        opts.minWeight = -500;
        opts.maxWeight = 500;
        opts.seed = static_cast<unsigned>(1000 + trial);

        if (trial % 4 == 0) {
            // Dense regime (30% - 75% density)
            opts.edges = std::max(n - 1, static_cast<int>(maxSimple * (0.30 + 0.45 * (trial % 2))));
        } else if (connected) {
            opts.edges = std::min(maxSimple, (n - 1) + static_cast<int>(rng() % (3 * n)));
        } else {
            opts.edges = static_cast<int>(rng() % (n + 1)); // sparse disconnected forests
        }

        Graph g = generateGraph(opts);
        MSTResult krRank = kruskal.solve(g, true, UnionMode::ByRank);
        MSTResult krSize = kruskal.solve(g, true, UnionMode::BySize);
        MSTResult prHeap = prim.solveHeap(g);
        MSTResult prMat = prim.solveMatrix(g);

        std::string tag = "Random trial #" + std::to_string(trial);
        check(krRank.totalWeight == krSize.totalWeight &&
              krRank.totalWeight == prHeap.totalWeight &&
              krRank.totalWeight == prMat.totalWeight,
              tag + ": totalWeight mismatch across algorithms");
        check(krRank.componentCount == krSize.componentCount &&
              krRank.componentCount == prHeap.componentCount &&
              krRank.componentCount == prMat.componentCount,
              tag + ": componentCount mismatch across algorithms");

        verifyForestValidity(g, krRank, tag + " Kruskal");
        verifyForestValidity(g, prHeap, tag + " PrimHeap");
        verifyForestValidity(g, prMat, tag + " PrimMatrix");
    }
}
} // namespace

int main(int argc, char** argv) {
    try {
        std::string sourceFile = __FILE__;
        std::string round2Dir = argc > 1
            ? std::string(argv[1])
            : sourceFile.substr(0, sourceFile.find_last_of("/\\")) + "/../examples/round2";

        testUnionFindModes();
        testRound2Fixtures(round2Dir);
        testEdgeCasesAndLimits();
        testRandomCrossValidation();

        std::cout << "PASS: Round 2 Week 2 test suite (" << totalChecks
                  << " checks across DSU modes, 5 fixtures, edge cases, and 60 random graphs).\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL after " << totalChecks << " checks: " << error.what() << '\n';
        return 1;
    }
}
