#ifndef PRIM_H
#define PRIM_H

#include "Graph.h"
#include "MSTResult.h"
#include <utility>
#include <vector>

class Prim {
public:
    static const int MAX_MATRIX_VERTICES = 15000;

    using AdjacencyList = std::vector<std::vector<std::pair<int, int>>>;

    struct AdjacencyMatrix {
        int vertexCount = 0;
        std::vector<long long> weights;
    };

    static AdjacencyList buildAdjacencyList(const Graph& graph);
    static AdjacencyMatrix buildAdjacencyMatrix(const Graph& graph);

    // Sparse-graph variant: Adjacency List + Binary Min-Heap (supports MSF).
    MSTResult solveHeap(const Graph& graph) const;
    MSTResult solveHeapFromAdjacency(const AdjacencyList& adj) const;

    // Dense-graph variant: Adjacency Matrix + O(V^2) linear scan (supports MSF).
    MSTResult solveMatrix(const Graph& graph) const;
    MSTResult solveMatrixFromMatrix(const AdjacencyMatrix& matrix) const;
};

#endif
