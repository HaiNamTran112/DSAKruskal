#ifndef UNION_FIND_H
#define UNION_FIND_H

#include <vector>

enum class UnionMode {
    ByRank,
    BySize,
    Naive
};

class UnionFind {
private:
    std::vector<int> parent;
    std::vector<int> setSize;
    std::vector<int> rank;
    int componentCount;
    bool useCompression;
    UnionMode unionMode;
    long long totalFindHops;

public:
    UnionFind(int vertexCount,
              bool compressionEnabled = true,
              UnionMode mode = UnionMode::ByRank);
    int findRoot(int vertex);
    bool unite(int firstVertex, int secondVertex);
    int getComponentCount() const;
    int getParent(int vertex) const;
    int getSetSize(int vertex) const;
    int getRank(int vertex) const;
    UnionMode getUnionMode() const;
    long long getTotalFindHops() const;
    void resetFindHops();
};

#endif
