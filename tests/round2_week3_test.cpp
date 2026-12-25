#include "GraphGenerator.h"
#include "GraphInput.h"
#include "Kruskal.h"
#include "Prim.h"
#include "UnionFind.h"
#include <climits>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
int checksPassed = 0;

void expect(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error("FAILED: " + message);
    }
    ++checksPassed;
}

void verifyForestValidity(const Graph& graph, const MSTResult& result, const std::string& tag) {
    expect(result.edges.size() == static_cast<std::size_t>(graph.vertexCount - result.componentCount),
           tag + ": edge count must equal V - componentCount");
    expect(result.hasSpanningTree == (graph.vertexCount > 0 && result.componentCount == 1),
           tag + ": hasSpanningTree flag mismatch");

    UnionFind checker(graph.vertexCount, true, UnionMode::ByRank);
    long long weightSum = 0;
    for (std::size_t i = 0; i < result.edges.size(); ++i) {
        const Edge& e = result.edges[i];
        expect(checker.unite(e.from, e.to), tag + ": selected edges must be acyclic");
        weightSum += e.weight;
    }
    expect(weightSum == result.totalWeight, tag + ": sum of selected edge weights must match totalWeight");
    expect(checker.getComponentCount() == result.componentCount,
           tag + ": forest component count mismatch");
}

Graph loadFixture(const std::string& path) {
    std::ifstream file(path.c_str());
    if (!file) {
        throw std::runtime_error("Cannot open fixture: " + path);
    }
    return GraphInput::read(file);
}

Graph removeUndirectedEdge(const Graph& g, int u, int v) {
    Graph out;
    out.vertexCount = g.vertexCount;
    for (std::size_t i = 0; i < g.edges.size(); ++i) {
        const Edge& e = g.edges[i];
        if ((e.from == u && e.to == v) || (e.from == v && e.to == u)) {
            continue;
        }
        out.edges.push_back(e);
    }
    return out;
}

void testVietnamConnected(const std::string& dir) {
    const Graph g = loadFixture(dir + "/vietnam_cities.txt");
    expect(g.vertexCount == 20, "Vietnam connected graph should have 20 cities");
    expect(g.edges.size() == 35, "Vietnam connected graph should have 35 corridors");

    Kruskal kruskal;
    Prim prim;
    const MSTResult rKruskal = kruskal.solve(g);
    const MSTResult rRadix = kruskal.solveRadix(g);
    const MSTResult rPrimHeap = prim.solveHeap(g);
    const MSTResult rPrimMatrix = prim.solveMatrix(g);

    verifyForestValidity(g, rKruskal, "Vietnam-Kruskal");
    verifyForestValidity(g, rRadix, "Vietnam-Radix");
    verifyForestValidity(g, rPrimHeap, "Vietnam-PrimHeap");
    verifyForestValidity(g, rPrimMatrix, "Vietnam-PrimMatrix");

    expect(rKruskal.totalWeight == 3055, "Vietnam MST hand-traced total weight must equal 3055 km");
    expect(rRadix.totalWeight == 3055, "Kruskal-Radix must match Vietnam MST (3055 km)");
    expect(rPrimHeap.totalWeight == 3055, "Prim-Heap must match Vietnam MST (3055 km)");
    expect(rPrimMatrix.totalWeight == 3055, "Prim-Matrix must match Vietnam MST (3055 km)");

    const Graph cutVinhHue = removeUndirectedEdge(g, 7, 8);
    const MSTResult rCut1K = kruskal.solve(cutVinhHue);
    const MSTResult rCut1P = prim.solveHeap(cutVinhHue);
    verifyForestValidity(cutVinhHue, rCut1K, "CutVinhHue-Kruskal");
    verifyForestValidity(cutVinhHue, rCut1P, "CutVinhHue-PrimHeap");
    expect(rCut1K.totalWeight == 3350 && rCut1P.totalWeight == 3350,
           "Cutting Vinh-Hue must increase MST from 3055 to 3350 km (+295 km)");

    const Graph cutHueDanang = removeUndirectedEdge(g, 8, 9);
    const MSTResult rCut2K = kruskal.solve(cutHueDanang);
    const MSTResult rCut2P = prim.solveMatrix(cutHueDanang);
    verifyForestValidity(cutHueDanang, rCut2K, "CutHueDaNang-Kruskal");
    verifyForestValidity(cutHueDanang, rCut2P, "CutHueDaNang-PrimMatrix");
    expect(rCut2K.totalWeight == 3370 && rCut2P.totalWeight == 3370,
           "Cutting Hue-DaNang must increase MST from 3055 to 3370 km (+315 km)");
}

void testVietnamMSF(const std::string& dir) {
    const Graph g = loadFixture(dir + "/vietnam_cities_msf.txt");
    expect(g.vertexCount == 23, "Vietnam MSF graph should have 23 vertices (mainland + islands)");
    expect(g.edges.size() == 36, "Vietnam MSF graph should have 36 corridors");

    Kruskal kruskal;
    Prim prim;
    const MSTResult rK = kruskal.solve(g);
    const MSTResult rR = kruskal.solveRadix(g);
    const MSTResult rPH = prim.solveHeap(g);
    const MSTResult rPM = prim.solveMatrix(g);

    verifyForestValidity(g, rK, "VietnamMSF-Kruskal");
    verifyForestValidity(g, rR, "VietnamMSF-Radix");
    verifyForestValidity(g, rPH, "VietnamMSF-PrimHeap");
    verifyForestValidity(g, rPM, "VietnamMSF-PrimMatrix");

    expect(rK.componentCount == 3, "Vietnam island graph must have 3 components");
    expect(rK.totalWeight == 3215, "Vietnam MSF total weight must equal 3215 km");
    expect(rR.totalWeight == 3215 && rPH.totalWeight == 3215 && rPM.totalWeight == 3215,
           "All four solvers must agree on Vietnam MSF total weight (3215 km)");
}

void testRadixSortEdgeCases() {
    Graph empty;
    empty.vertexCount = 0;
    Kruskal::sortEdgesRadix(empty);
    expect(Kruskal::isSortedByWeight(empty), "Radix sort on empty graph");

    Graph single;
    single.vertexCount = 2;
    single.edges.push_back({0, 1, -42});
    Kruskal::sortEdgesRadix(single);
    expect(Kruskal::isSortedByWeight(single) && single.edges[0].weight == -42,
           "Radix sort on single-edge graph");

    Graph extremes;
    extremes.vertexCount = 6;
    extremes.edges.push_back({0, 1, INT_MAX});
    extremes.edges.push_back({1, 2, -1});
    extremes.edges.push_back({2, 3, INT_MIN});
    extremes.edges.push_back({3, 4, 0});
    extremes.edges.push_back({4, 5, 1});
    extremes.edges.push_back({0, 5, -100000});
    extremes.edges.push_back({1, 4, 100000});
    extremes.edges.push_back({2, 5, -1});

    Graph radixCopy = extremes;
    Kruskal::sortEdgesRadix(radixCopy);
    expect(Kruskal::isSortedByWeight(radixCopy), "Radix sort handles INT_MIN..INT_MAX");
    expect(radixCopy.edges.front().weight == INT_MIN, "First weight must be INT_MIN");
    expect(radixCopy.edges.back().weight == INT_MAX, "Last weight must be INT_MAX");

    Graph equalW;
    equalW.vertexCount = 50;
    for (int i = 0; i < 49; ++i) {
        equalW.edges.push_back({i, i + 1, 777});
    }
    Kruskal kruskal;
    const MSTResult rEqStd = kruskal.solve(equalW);
    const MSTResult rEqRad = kruskal.solveRadix(equalW);
    expect(rEqRad.totalWeight == rEqStd.totalWeight && rEqRad.edges.size() == 49,
           "Radix sort byte-skip path preserves MST on equal-weight graph");

    GeneratorOptions opt;
    opt.vertices = 500;
    opt.edges = 15000;
    opt.minWeight = -50000;
    opt.maxWeight = 50000;
    opt.seed = 2026;
    const Graph rnd = generateGraph(opt);

    Prim prim;
    const MSTResult rStd = kruskal.solve(rnd);
    const MSTResult rRadix = kruskal.solveRadix(rnd);
    const MSTResult rPrim = prim.solveHeap(rnd);
    verifyForestValidity(rnd, rRadix, "Random-Radix");
    expect(rRadix.totalWeight == rStd.totalWeight && rRadix.totalWeight == rPrim.totalWeight,
           "Kruskal-Radix matches Kruskal-StdSort and Prim-Heap");
}
void testAdversarialDenseCrossCheck() {
    const int n = 40;
    Graph g;
    g.vertexCount = n;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            const int w = (j == i + 1) ? 1 : ((n - i) + 10);
            g.edges.push_back({i, j, w});
        }
    }

    Kruskal kruskal;
    Prim prim;
    const MSTResult rK = kruskal.solve(g);
    const MSTResult rR = kruskal.solveRadix(g);
    const MSTResult rPH = prim.solveHeap(g);
    const MSTResult rPM = prim.solveMatrix(g);

    verifyForestValidity(g, rK, "AdvDense-Kruskal");
    verifyForestValidity(g, rR, "AdvDense-Radix");
    verifyForestValidity(g, rPH, "AdvDense-PrimHeap");
    verifyForestValidity(g, rPM, "AdvDense-PrimMatrix");

    expect(rK.totalWeight == n - 1 && rR.totalWeight == n - 1 &&
           rPH.totalWeight == n - 1 && rPM.totalWeight == n - 1,
           "Adversarial dense K_40 must yield MST weight V - 1 = 39 across all 4 solvers");
}
} // namespace

int main(int argc, char** argv) {
    try {
        const std::string dir = (argc > 1) ? argv[1] : "examples/round2";
        testVietnamConnected(dir);
        testVietnamMSF(dir);
        testRadixSortEdgeCases();
        testAdversarialDenseCrossCheck();
        std::cout << "All Round 2 Week 3 tests PASSED (" << checksPassed << " checks).\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
