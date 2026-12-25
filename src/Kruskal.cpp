#include "Kruskal.h"
#include "GraphInput.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>
using namespace std;

bool compareEdges(const Edge& first, const Edge& second) {
    if (first.weight != second.weight) {
        return first.weight < second.weight;
    }
    if (first.from != second.from) {
        return first.from < second.from;
    }
    return first.to < second.to;
}

MSTResult Kruskal::solve(const Graph& graph, bool useCompression, UnionMode mode) {
    GraphInput::validate(graph);
    Graph sortedGraph = graph;
    sortEdges(sortedGraph);
    return solveSortedUnchecked(sortedGraph, useCompression, mode);
}

MSTResult Kruskal::solveRadix(const Graph& graph, bool useCompression, UnionMode mode) {
    GraphInput::validate(graph);
    Graph sortedGraph = graph;
    sortEdgesRadix(sortedGraph);
    return solveSortedUnchecked(sortedGraph, useCompression, mode);
}

void Kruskal::sortEdges(Graph& graph) {
    sort(graph.edges.begin(), graph.edges.end(), compareEdges);
}

void Kruskal::sortEdgesRadix(Graph& graph) {
    const std::size_t n = graph.edges.size();
    if (n <= 1) {
        return;
    }

    std::vector<Edge> buffer(n);
    Edge* src = graph.edges.data();
    Edge* dst = buffer.data();

    // 4-pass 8-bit LSD Radix Sort on signed 32-bit integer weights.
    // Flipping the sign bit (XOR 0x80000000) maps signed int32 order to unsigned uint32 order.
    for (int shift = 0; shift < 32; shift += 8) {
        std::size_t counts[256] = {0};
        for (std::size_t i = 0; i < n; ++i) {
            const std::uint32_t key =
                static_cast<std::uint32_t>(src[i].weight) ^ 0x80000000u;
            ++counts[(key >> shift) & 0xFFu];
        }

        // Skip pass when all keys share the same byte (frequent for bounded weight ranges).
        const std::uint32_t firstKey =
            static_cast<std::uint32_t>(src[0].weight) ^ 0x80000000u;
        if (counts[(firstKey >> shift) & 0xFFu] == n) {
            continue;
        }

        std::size_t offsets[256];
        std::size_t running = 0;
        for (int bucket = 0; bucket < 256; ++bucket) {
            offsets[bucket] = running;
            running += counts[bucket];
        }

        for (std::size_t i = 0; i < n; ++i) {
            const std::uint32_t key =
                static_cast<std::uint32_t>(src[i].weight) ^ 0x80000000u;
            const std::uint32_t byteVal = (key >> shift) & 0xFFu;
            dst[offsets[byteVal]++] = src[i];
        }

        std::swap(src, dst);
    }

    if (src != graph.edges.data()) {
        graph.edges.swap(buffer);
    }
}

bool Kruskal::isSorted(const Graph& graph) {
    return is_sorted(graph.edges.begin(), graph.edges.end(), compareEdges);
}

bool Kruskal::isSortedByWeight(const Graph& graph) {
    for (std::size_t i = 1; i < graph.edges.size(); ++i) {
        if (graph.edges[i].weight < graph.edges[i - 1].weight) {
            return false;
        }
    }
    return true;
}

MSTResult Kruskal::solveSorted(const Graph& graph, bool useCompression, UnionMode mode) {
    GraphInput::validate(graph);
    if (!isSorted(graph)) {
        throw std::invalid_argument("solveSorted requires sorted edges.");
    }
    return solveSortedUnchecked(graph, useCompression, mode);
}

MSTResult Kruskal::solveSortedUnchecked(const Graph& graph, bool useCompression, UnionMode mode) {
    MSTResult result;
    result.componentCount = graph.vertexCount;
    if (graph.vertexCount == 0) {
        return result;
    }
    UnionFind groups(graph.vertexCount, useCompression, mode);
    const std::size_t edgeCount = graph.edges.size();
    int selectedEdgeCount = 0;
    result.edges.reserve(static_cast<std::size_t>(graph.vertexCount - 1));

    for (std::size_t index = 0; index < edgeCount; ++index) {
        const Edge& edge = graph.edges[index];
        ++result.edgesExamined;
        if (groups.unite(edge.from, edge.to)) {
            result.edges.push_back(edge);
            result.totalWeight += edge.weight;
            ++selectedEdgeCount;

            if (selectedEdgeCount == graph.vertexCount - 1) {
                break;
            }
        }
    }
    result.componentCount = groups.getComponentCount();
    result.hasSpanningTree = (result.componentCount == 1);
    return result;
}
