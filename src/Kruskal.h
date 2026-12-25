#ifndef KRUSKAL_H
#define KRUSKAL_H

#include "Graph.h"
#include "MSTResult.h"
#include "UnionFind.h"

class Kruskal {
public:
    MSTResult solve(const Graph& graph,
                    bool useCompression = true,
                    UnionMode mode = UnionMode::ByRank);
    // Week 3 optimization experiment: O(E) 4-pass 8-bit LSD Radix Sort on int32 weights.
    MSTResult solveRadix(const Graph& graph,
                         bool useCompression = true,
                         UnionMode mode = UnionMode::ByRank);
    // Input edges must already follow Kruskal's weight/from/to ordering.
    // Validates input and sorted order before running the Union-Find pass.
    MSTResult solveSorted(const Graph& sortedGraph,
                          bool useCompression = true,
                          UnionMode mode = UnionMode::ByRank);
    // Benchmark-only Union-Find pass: assumes caller validated and sorted the graph.
    MSTResult solveSortedUnchecked(const Graph& sortedGraph,
                                   bool useCompression = true,
                                   UnionMode mode = UnionMode::ByRank);
    static void sortEdges(Graph& graph);
    static void sortEdgesRadix(Graph& graph);
    static bool isSorted(const Graph& graph);
    static bool isSortedByWeight(const Graph& graph);
};

#endif
