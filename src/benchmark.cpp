#include "GraphGenerator.h"
#include "GraphInput.h"
#include "Kruskal.h"
#include "Prim.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using Clock = std::chrono::steady_clock;

double elapsedMs(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

double median(std::vector<double> values) {
    if (values.empty()) {
        return -1.0;
    }
    std::sort(values.begin(), values.end());
    const std::size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    return 0.5 * (values[mid - 1] + values[mid]);
}

std::string formatMs(double value) {
    if (value < 0.0) {
        return "NA";
    }
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(4) << value;
    return oss.str();
}

void verifyMatch(const MSTResult& actual, const MSTResult& reference, const std::string& label) {
    if (actual.totalWeight != reference.totalWeight ||
        actual.componentCount != reference.componentCount ||
        actual.edges.size() != reference.edges.size() ||
        actual.hasSpanningTree != reference.hasSpanningTree) {
        throw std::runtime_error("Result mismatch for " + label +
                                 ": weight=" + std::to_string(actual.totalWeight) +
                                 " vs ref=" + std::to_string(reference.totalWeight));
    }
}

// Adversarial dense complete graph K_n for lazy-push Binary-Heap Prim:
// - Spine edge (i, i+1) has weight 1, so Prim visits vertices in order 0, 1, ..., n-1.
// - Non-spine edge (i, j) with j > i+1 has weight (n - i) + 10, strictly decreasing with i.
// Thus at step i, every unvisited vertex j > i+1 beats its previous bestWeight[j] and
// forces a minHeap.push(), triggering Theta(E) = n*(n-1)/2 heap insertions (worst-case O(E log V)).
Graph generateAdversarialPrimHeapDense(int n) {
    Graph g;
    g.vertexCount = n;
    const std::size_t totalEdges = static_cast<std::size_t>(n) * static_cast<std::size_t>(n - 1) / 2;
    g.edges.reserve(totalEdges);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            const int w = (j == i + 1) ? 1 : ((n - i) + 10);
            g.edges.push_back({i, j, w});
        }
    }
    return g;
}

struct BenchmarkCase {
    std::string label;
    int vertices;
    int edges;
    unsigned seed;
    bool adversarialDense;
};

struct BenchmarkRow {
    std::string label;
    int vertices = 0;
    int edges = 0;
    double densityPct = 0.0;
    int repeats = 0;
    double kruskalStdSortMs = -1.0;
    double kruskalDsuMs = -1.0;
    double kruskalStdTotalMs = -1.0;
    double kruskalRadixSortMs = -1.0;
    double kruskalRadixTotalMs = -1.0;
    double primHeapBuildMs = -1.0;
    double primHeapSolveMs = -1.0;
    double primHeapTotalMs = -1.0;
    double primMatrixBuildMs = -1.0;
    double primMatrixSolveMs = -1.0;
    double primMatrixTotalMs = -1.0;
    long long totalWeight = 0;
    int components = 0;
    std::string fastestTotal;
    std::string fastestCore;
    std::string matrixNote;
};

BenchmarkRow runCase(const BenchmarkCase& bc, int repeats) {
    Graph original;
    if (bc.adversarialDense) {
        original = generateAdversarialPrimHeapDense(bc.vertices);
    } else {
        GeneratorOptions options;
        options.vertices = bc.vertices;
        options.edges = bc.edges;
        options.minWeight = -10000;
        options.maxWeight = 10000;
        options.seed = bc.seed;
        options.connected = true;
        original = generateGraph(options);
    }
    GraphInput::validate(original);

    Kruskal kruskal;
    Prim prim;
    const MSTResult reference = kruskal.solve(original, true, UnionMode::ByRank);
    if (bc.adversarialDense && reference.totalWeight != static_cast<long long>(bc.vertices - 1)) {
        throw std::runtime_error("Adversarial dense graph MST weight should equal V - 1.");
    }

    std::vector<double> kStdSort, kDsu, kStdTotal;
    std::vector<double> kRadixSort, kRadixTotal;
    std::vector<double> pHeapBuild, pHeapSolve, pHeapTotal;
    std::vector<double> pMatBuild, pMatSolve, pMatTotal;

    // Warm-up (trial = -1) + `repeats` measured trials.
    // Input generation and copy of `original` are outside timing regions.
    for (int trial = -1; trial < repeats; ++trial) {
        {
            Graph work = original;
            auto t0 = Clock::now();
            Kruskal::sortEdges(work);
            double sortMs = elapsedMs(t0);

            auto t1 = Clock::now();
            MSTResult res = kruskal.solveSortedUnchecked(work, true, UnionMode::ByRank);
            double dsuMs = elapsedMs(t1);

            verifyMatch(res, reference, "Kruskal-StdSort");
            if (trial >= 0) {
                kStdSort.push_back(sortMs);
                kDsu.push_back(dsuMs);
                kStdTotal.push_back(sortMs + dsuMs);
            }
        }

        {
            Graph work = original;
            auto t0 = Clock::now();
            Kruskal::sortEdgesRadix(work);
            double sortMs = elapsedMs(t0);

            auto t1 = Clock::now();
            MSTResult res = kruskal.solveSortedUnchecked(work, true, UnionMode::ByRank);
            double dsuMs = elapsedMs(t1);

            verifyMatch(res, reference, "Kruskal-Radix");
            if (trial >= 0) {
                kRadixSort.push_back(sortMs);
                kRadixTotal.push_back(sortMs + dsuMs);
            }
        }

        {
            auto t0 = Clock::now();
            Prim::AdjacencyList adj = Prim::buildAdjacencyList(original);
            double buildMs = elapsedMs(t0);

            auto t1 = Clock::now();
            MSTResult res = prim.solveHeapFromAdjacency(adj);
            double solveMs = elapsedMs(t1);

            verifyMatch(res, reference, "Prim-Heap");
            if (trial >= 0) {
                pHeapBuild.push_back(buildMs);
                pHeapSolve.push_back(solveMs);
                pHeapTotal.push_back(buildMs + solveMs);
            }
        }

        if (bc.vertices <= Prim::MAX_MATRIX_VERTICES) {
            auto t0 = Clock::now();
            Prim::AdjacencyMatrix matrix = Prim::buildAdjacencyMatrix(original);
            double buildMs = elapsedMs(t0);

            auto t1 = Clock::now();
            MSTResult res = prim.solveMatrixFromMatrix(matrix);
            double solveMs = elapsedMs(t1);

            verifyMatch(res, reference, "Prim-Matrix");
            if (trial >= 0) {
                pMatBuild.push_back(buildMs);
                pMatSolve.push_back(solveMs);
                pMatTotal.push_back(buildMs + solveMs);
            }
        }
    }

    BenchmarkRow row;
    row.label = bc.label;
    row.vertices = bc.vertices;
    row.edges = static_cast<int>(original.edges.size());
    const double maxEdges = 0.5 * static_cast<double>(bc.vertices) * (bc.vertices - 1);
    row.densityPct = (maxEdges > 0.0) ? (100.0 * static_cast<double>(row.edges) / maxEdges) : 0.0;
    row.repeats = repeats;
    row.kruskalStdSortMs = median(kStdSort);
    row.kruskalDsuMs = median(kDsu);
    row.kruskalStdTotalMs = median(kStdTotal);
    row.kruskalRadixSortMs = median(kRadixSort);
    row.kruskalRadixTotalMs = median(kRadixTotal);
    row.primHeapBuildMs = median(pHeapBuild);
    row.primHeapSolveMs = median(pHeapSolve);
    row.primHeapTotalMs = median(pHeapTotal);
    row.primMatrixBuildMs = median(pMatBuild);
    row.primMatrixSolveMs = median(pMatSolve);
    row.primMatrixTotalMs = median(pMatTotal);
    row.totalWeight = reference.totalWeight;
    row.components = reference.componentCount;
    row.matrixNote = (bc.vertices <= Prim::MAX_MATRIX_VERTICES)
        ? "OK"
        : "SKIPPED_OOM_LIMIT";

    double bestTotal = row.kruskalStdTotalMs;
    row.fastestTotal = "Kruskal";
    if (row.primHeapTotalMs < bestTotal) {
        bestTotal = row.primHeapTotalMs;
        row.fastestTotal = "Prim-Heap";
    }
    if (row.primMatrixTotalMs >= 0.0 && row.primMatrixTotalMs < bestTotal) {
        row.fastestTotal = "Prim-Matrix";
    }

    double bestCore = row.kruskalStdTotalMs;
    row.fastestCore = "Kruskal";
    if (row.primHeapSolveMs < bestCore) {
        bestCore = row.primHeapSolveMs;
        row.fastestCore = "Prim-Heap";
    }
    if (row.primMatrixSolveMs >= 0.0 && row.primMatrixSolveMs < bestCore) {
        row.fastestCore = "Prim-Matrix";
    }

    return row;
}

void writeHeader(std::ostream& out) {
    out << "case,vertices,edges,density_pct,repeats,"
        << "kruskal_std_sort_ms,kruskal_dsu_ms,kruskal_std_total_ms,"
        << "kruskal_radix_sort_ms,kruskal_radix_total_ms,"
        << "prim_heap_build_ms,prim_heap_solve_ms,prim_heap_total_ms,"
        << "prim_matrix_build_ms,prim_matrix_solve_ms,prim_matrix_total_ms,"
        << "fastest_total,fastest_core,matrix_status,total_weight,components\n";
}

void writeRow(std::ostream& out, const BenchmarkRow& r) {
    out << r.label << ',' << r.vertices << ',' << r.edges << ','
        << std::fixed << std::setprecision(4) << r.densityPct << ','
        << r.repeats << ','
        << formatMs(r.kruskalStdSortMs) << ','
        << formatMs(r.kruskalDsuMs) << ','
        << formatMs(r.kruskalStdTotalMs) << ','
        << formatMs(r.kruskalRadixSortMs) << ','
        << formatMs(r.kruskalRadixTotalMs) << ','
        << formatMs(r.primHeapBuildMs) << ','
        << formatMs(r.primHeapSolveMs) << ','
        << formatMs(r.primHeapTotalMs) << ','
        << formatMs(r.primMatrixBuildMs) << ','
        << formatMs(r.primMatrixSolveMs) << ','
        << formatMs(r.primMatrixTotalMs) << ','
        << r.fastestTotal << ',' << r.fastestCore << ','
        << r.matrixNote << ',' << r.totalWeight << ',' << r.components << '\n';
}

void runSuite(const std::vector<BenchmarkCase>& cases,
              int repeats,
              const std::string& csvPath,
              const std::string& title) {
    std::ofstream file;
    if (!csvPath.empty()) {
        file.open(csvPath.c_str());
        if (!file) {
            throw std::runtime_error("Cannot open CSV file: " + csvPath);
        }
    }

    std::cout << "\n=== " << title << " ===\n";
    writeHeader(std::cout);
    if (file) {
        writeHeader(file);
    }

    for (std::size_t i = 0; i < cases.size(); ++i) {
        std::cerr << "[Running] " << cases[i].label
                  << " (V=" << cases[i].vertices
                  << ", E=" << cases[i].edges << ")..." << std::flush;
        BenchmarkRow r = runCase(cases[i], repeats);
        std::cerr << " done (fastest_total=" << r.fastestTotal
                  << ", fastest_core=" << r.fastestCore << ")\n";
        writeRow(std::cout, r);
        if (file) {
            writeRow(file, r);
            file.flush();
        }
    }
}
} // namespace

int main(int argc, char** argv) {
    try {
        int repeats = 5;
        int denseCap = 2000000;
        std::string mstCsv;
        std::string crossoverCsv;
        bool runMain = true;
        bool runCrossover = true;

        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--mst" && i + 1 < argc) {
                mstCsv = argv[++i];
            } else if (arg == "--crossover" && i + 1 < argc) {
                crossoverCsv = argv[++i];
            } else if (arg == "--repeats" && i + 1 < argc) {
                repeats = std::stoi(argv[++i]);
                if (repeats < 1) throw std::invalid_argument("--repeats must be >= 1");
            } else if (arg == "--dense-cap" && i + 1 < argc) {
                denseCap = std::stoi(argv[++i]);
                if (denseCap < 100000 || denseCap > GraphInput::MAX_EDGES) {
                    throw std::invalid_argument("--dense-cap out of valid range.");
                }
            } else if (arg == "--only-main") {
                runCrossover = false;
            } else if (arg == "--only-crossover") {
                runMain = false;
            } else if (arg == "--help" || arg == "-h") {
                std::cout << "Usage: DSA_benchmark [--mst out.csv] [--crossover out.csv] "
                          << "[--repeats 5] [--dense-cap 2000000] [--only-main|--only-crossover]\n";
                return 0;
            } else if (argc == 2 && arg[0] != '-') {
                mstCsv = arg;
                runCrossover = false;
            } else {
                throw std::invalid_argument("Unknown argument: " + arg);
            }
        }

        if (runMain) {
            std::vector<BenchmarkCase> mainCases;
            mainCases.push_back({"n1k_sparse", 1000, 4000, 42, false});
            mainCases.push_back({"n1k_dense_80pct", 1000, 400000, 43, false});
            mainCases.push_back({"n2k_adversarial_dense", 2000, 1999000, 0, true});
            mainCases.push_back({"n10k_sparse", 10000, 40000, 44, false});
            mainCases.push_back({"n10k_dense", 10000, denseCap, 45, false});
            mainCases.push_back({"n100k_sparse", 100000, 400000, 46, false});
            mainCases.push_back({"n100k_dense_capped", 100000, denseCap, 47, false});
            runSuite(mainCases, repeats, mstCsv, "Week 3 Main Scaling & Adversarial Benchmark (Kruskal vs Prim-Heap vs Prim-Matrix)");
        }

        if (runCrossover) {
            std::vector<BenchmarkCase> sweepCases;
            const double densities2k[] = {0.005, 0.01, 0.02, 0.05, 0.10, 0.20, 0.35, 0.50, 0.70, 0.90};
            const long long max2k = 2000LL * 1999LL / 2;
            for (std::size_t i = 0; i < sizeof(densities2k) / sizeof(densities2k[0]); ++i) {
                int edges = static_cast<int>(std::llround(densities2k[i] * static_cast<double>(max2k)));
                if (edges < 1999) edges = 1999;
                std::ostringstream lbl;
                lbl << "n2k_d" << std::fixed << std::setprecision(1) << (densities2k[i] * 100.0) << "pct";
                sweepCases.push_back({lbl.str(), 2000, edges, static_cast<unsigned>(100 + i), false});
            }

            const double densities5k[] = {0.002, 0.005, 0.01, 0.02, 0.05, 0.10, 0.16};
            const long long max5k = 5000LL * 4999LL / 2;
            for (std::size_t i = 0; i < sizeof(densities5k) / sizeof(densities5k[0]); ++i) {
                int edges = static_cast<int>(std::llround(densities5k[i] * static_cast<double>(max5k)));
                if (edges < 4999) edges = 4999;
                if (edges > denseCap) edges = denseCap;
                std::ostringstream lbl;
                lbl << "n5k_d" << std::fixed << std::setprecision(1) << (densities5k[i] * 100.0) << "pct";
                sweepCases.push_back({lbl.str(), 5000, edges, static_cast<unsigned>(200 + i), false});
            }

            runSuite(sweepCases, repeats, crossoverCsv, "Week 3 Crossover Density Sweep (n=2000 and n=5000)");
        }
    } catch (const std::exception& error) {
        std::cerr << "Benchmark error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
