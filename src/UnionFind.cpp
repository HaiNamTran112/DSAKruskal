#include "UnionFind.h"
#include <stdexcept>
using namespace std;

UnionFind::UnionFind(int vertexCount, bool compressionEnabled, UnionMode mode)
    : componentCount(vertexCount),
      useCompression(compressionEnabled),
      unionMode(mode),
      totalFindHops(0) {
    if (vertexCount < 0) {
        throw invalid_argument("Vertex count cannot be negative.");
    }
    parent.resize(vertexCount);
    setSize.resize(vertexCount, 1);
    rank.resize(vertexCount, 0);

    for (int vertex = 0; vertex < vertexCount; ++vertex) {
        parent[vertex] = vertex;
    }
}

int UnionFind::findRoot(int vertex) {
    if (vertex < 0 || vertex >= static_cast<int>(parent.size())) {
        throw out_of_range("Union-Find vertex index out of range.");
    }
    int root = vertex;
    while (parent[root] != root) {
        root = parent[root];
        ++totalFindHops;
    }
    if (useCompression) {
        while (parent[vertex] != root) {
            int nextVertex = parent[vertex];
            parent[vertex] = root;
            vertex = nextVertex;
        }
    }
    return root;
}

bool UnionFind::unite(int firstVertex, int secondVertex) {
    // Validate both arguments before path compression can change either path.
    if (firstVertex < 0 || secondVertex < 0 ||
        firstVertex >= static_cast<int>(parent.size()) ||
        secondVertex >= static_cast<int>(parent.size())) {
        throw out_of_range("Union-Find vertex index out of range.");
    }
    int firstRoot = findRoot(firstVertex);
    int secondRoot = findRoot(secondVertex);
    if (firstRoot == secondRoot) {
        return false;
    }

    if (unionMode == UnionMode::ByRank) {
        if (rank[firstRoot] < rank[secondRoot]) {
            int temporary = firstRoot;
            firstRoot = secondRoot;
            secondRoot = temporary;
        }
        parent[secondRoot] = firstRoot;
        setSize[firstRoot] += setSize[secondRoot];
        if (rank[firstRoot] == rank[secondRoot]) {
            ++rank[firstRoot];
        }
    } else if (unionMode == UnionMode::BySize) {
        if (setSize[firstRoot] < setSize[secondRoot]) {
            int temporary = firstRoot;
            firstRoot = secondRoot;
            secondRoot = temporary;
        }
        parent[secondRoot] = firstRoot;
        setSize[firstRoot] += setSize[secondRoot];
    } else {
        // Naive union: always attach secondRoot under firstRoot without balancing.
        parent[secondRoot] = firstRoot;
        setSize[firstRoot] += setSize[secondRoot];
    }

    --componentCount;
    return true;
}

int UnionFind::getComponentCount() const {
    return componentCount;
}

int UnionFind::getParent(int vertex) const {
    return parent.at(vertex);
}

int UnionFind::getSetSize(int vertex) const {
    return setSize.at(vertex);
}

int UnionFind::getRank(int vertex) const {
    return rank.at(vertex);
}

UnionMode UnionFind::getUnionMode() const {
    return unionMode;
}

long long UnionFind::getTotalFindHops() const {
    return totalFindHops;
}

void UnionFind::resetFindHops() {
    totalFindHops = 0;
}
