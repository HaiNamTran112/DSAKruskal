#include "GraphInput.h"
#include "Kruskal.h"
#include "Prim.h"
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

void printResult(const Graph& graph, const MSTResult& result, const string& algorithmLabel) {
    if (algorithmLabel != "kruskal") {
        cout << "Algorithm: " << algorithmLabel << '\n';
    }
    if (graph.vertexCount == 0) {
        cout << "Empty graph: no spanning tree.\n";
    } else if (!result.hasSpanningTree) {
        cout << "Disconnected graph: no spanning tree.\n";
        cout << "Minimum spanning forest:\n";
    } else {
        cout << "Minimum spanning tree:\n";
    }
    int edgeCount = static_cast<int>(result.edges.size());
    for (int index = 0; index < edgeCount; ++index) {
        Edge edge = result.edges[index];
        cout << edge.from << " - " << edge.to << " | weight = " << edge.weight << '\n';
    }
    cout << "Selected edges: " << result.edges.size() << '\n';
    cout << "Edges examined: " << result.edgesExamined << '\n';
    cout << "Total weight: " << result.totalWeight << '\n';
    cout << "Components: " << result.componentCount << '\n';
}

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string algo = "kruskal";
    try {
        for (int i = 1; i < argc; ++i) {
            string arg = argv[i];
            if (arg == "--algo" && i + 1 < argc) {
                algo = argv[++i];
            } else if (arg == "--help" || arg == "-h") {
                cout << "Usage: DSA [--algo kruskal|prim-heap|prim-matrix]\n";
                return 0;
            } else {
                throw invalid_argument("Unknown argument: " + arg +
                                       ". Usage: DSA [--algo kruskal|prim-heap|prim-matrix]");
            }
        }
        if (algo != "kruskal" && algo != "prim-heap" && algo != "prim-matrix") {
            throw invalid_argument("Unsupported algorithm: " + algo +
                                   ". Choose one of: kruskal, prim-heap, prim-matrix.");
        }

        cout << "Enter V E, followed by E triples: from to weight (vertices: 0..V-1).\n"
             << "Finish input with EOF (Linux/macOS: Ctrl+D, Windows: Ctrl+Z then Enter).\n" << flush;

        Graph graph = GraphInput::read(cin);
        MSTResult result;
        if (algo == "kruskal") {
            Kruskal solver;
            result = solver.solve(graph);
        } else if (algo == "prim-heap") {
            Prim solver;
            result = solver.solveHeap(graph);
        } else {
            Prim solver;
            result = solver.solveMatrix(graph);
        }
        printResult(graph, result, algo);
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
