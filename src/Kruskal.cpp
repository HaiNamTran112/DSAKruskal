#include "Kruskal.h"
#include "GraphInput.h"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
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

void Kruskal::sortEdges(Graph& graph) {
    sort(graph.edges.begin(), graph.edges.end(), compareEdges);
}

bool Kruskal::isSorted(const Graph& graph) {
    return is_sorted(graph.edges.begin(), graph.edges.end(), compareEdges);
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
