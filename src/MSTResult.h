#ifndef MST_RESULT_H
#define MST_RESULT_H

#include <cstddef>
#include <vector>
#include "Edge.h"

struct MSTResult {
    std::vector<Edge> edges;
    long long totalWeight = 0;
    int componentCount = 0;
    bool hasSpanningTree = false;
    std::size_t edgesExamined = 0;
};

#endif
