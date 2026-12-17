#include "Prim.h"
#include "GraphInput.h"
#include <climits>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
struct HeapItem {
    long long weight;
    int to;
    int from;

    bool operator>(const HeapItem& other) const {
        if (weight != other.weight) {
            return weight > other.weight;
        }
        if (to != other.to) {
            return to > other.to;
        }
        return from > other.from;
    }
};
}

Prim::AdjacencyList Prim::buildAdjacencyList(const Graph& graph) {
    GraphInput::validate(graph);
    AdjacencyList adj(static_cast<std::size_t>(graph.vertexCount));
    for (std::size_t i = 0; i < graph.edges.size(); ++i) {
        const Edge& edge = graph.edges[i];
        if (edge.from == edge.to) {
            continue;
        }
        adj[edge.from].push_back({edge.to, edge.weight});
        adj[edge.to].push_back({edge.from, edge.weight});
    }
    return adj;
}

Prim::AdjacencyMatrix Prim::buildAdjacencyMatrix(const Graph& graph) {
    GraphInput::validate(graph);
    if (graph.vertexCount > MAX_MATRIX_VERTICES) {
        throw std::invalid_argument(
            "Adjacency matrix exceeds maximum vertex limit (" +
            std::to_string(MAX_MATRIX_VERTICES) + ").");
    }
    AdjacencyMatrix matrix;
    matrix.vertexCount = graph.vertexCount;
    const std::size_t n = static_cast<std::size_t>(graph.vertexCount);
    matrix.weights.assign(n * n, LLONG_MAX);

    for (std::size_t i = 0; i < graph.edges.size(); ++i) {
        const Edge& edge = graph.edges[i];
        if (edge.from == edge.to) {
            continue;
        }
        const std::size_t u = static_cast<std::size_t>(edge.from);
        const std::size_t v = static_cast<std::size_t>(edge.to);
        const long long w = static_cast<long long>(edge.weight);
        if (w < matrix.weights[u * n + v]) {
            matrix.weights[u * n + v] = w;
            matrix.weights[v * n + u] = w;
        }
    }
    return matrix;
}

MSTResult Prim::solveHeap(const Graph& graph) const {
    AdjacencyList adj = buildAdjacencyList(graph);
    return solveHeapFromAdjacency(adj);
}

MSTResult Prim::solveHeapFromAdjacency(const AdjacencyList& adj) const {
    MSTResult result;
    const int n = static_cast<int>(adj.size());
    if (n == 0) {
        return result;
    }

    std::vector<std::uint8_t> visited(static_cast<std::size_t>(n), 0);
    std::vector<long long> bestWeight(static_cast<std::size_t>(n), LLONG_MAX);
    std::priority_queue<HeapItem, std::vector<HeapItem>, std::greater<HeapItem>> minHeap;
    result.edges.reserve(static_cast<std::size_t>(n - 1));

    for (int start = 0; start < n; ++start) {
        if (visited[start]) {
            continue;
        }
        ++result.componentCount;
        bestWeight[start] = 0;
        minHeap.push({0, start, -1});

        while (!minHeap.empty()) {
            HeapItem current = minHeap.top();
            minHeap.pop();

            if (visited[current.to]) {
                continue;
            }
            visited[current.to] = 1;

            if (current.from != -1) {
                result.edges.push_back({current.from, current.to, static_cast<int>(current.weight)});
                result.totalWeight += current.weight;
            }

            const auto& neighbors = adj[current.to];
            for (std::size_t i = 0; i < neighbors.size(); ++i) {
                const int next = neighbors[i].first;
                const long long weight = static_cast<long long>(neighbors[i].second);
                ++result.edgesExamined;
                if (!visited[next] && weight < bestWeight[next]) {
                    bestWeight[next] = weight;
                    minHeap.push({weight, next, current.to});
                }
            }
        }
    }

    result.hasSpanningTree = (result.componentCount == 1);
    return result;
}

MSTResult Prim::solveMatrix(const Graph& graph) const {
    AdjacencyMatrix matrix = buildAdjacencyMatrix(graph);
    return solveMatrixFromMatrix(matrix);
}

MSTResult Prim::solveMatrixFromMatrix(const AdjacencyMatrix& matrix) const {
    MSTResult result;
    const int n = matrix.vertexCount;
    if (n == 0) {
        return result;
    }

    const std::size_t stride = static_cast<std::size_t>(n);
    std::vector<std::uint8_t> visited(stride, 0);
    std::vector<long long> minWeight(stride, LLONG_MAX);
    std::vector<int> parent(stride, -1);
    result.edges.reserve(static_cast<std::size_t>(n - 1));

    for (int step = 0; step < n; ++step) {
        int chosen = -1;
        long long best = LLONG_MAX;
        for (int v = 0; v < n; ++v) {
            if (!visited[v] && (chosen == -1 || minWeight[v] < best)) {
                chosen = v;
                best = minWeight[v];
            }
        }

        visited[chosen] = 1;
        if (parent[chosen] == -1) {
            ++result.componentCount;
        } else {
            result.edges.push_back({parent[chosen], chosen, static_cast<int>(minWeight[chosen])});
            result.totalWeight += minWeight[chosen];
        }

        const std::size_t rowOffset = static_cast<std::size_t>(chosen) * stride;
        for (int v = 0; v < n; ++v) {
            if (!visited[v]) {
                ++result.edgesExamined;
                const long long w = matrix.weights[rowOffset + static_cast<std::size_t>(v)];
                if (w < minWeight[v]) {
                    minWeight[v] = w;
                    parent[v] = chosen;
                }
            }
        }
    }

    result.hasSpanningTree = (result.componentCount == 1);
    return result;
}
