#include "UnionFind.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
using Clock = std::chrono::steady_clock;

// Guard threshold for Naive mode on kruskal_mixed_4n:
// Empirically, a single Naive trial at n=100,000 takes ~92s (~7.11B hops) because
// unbalanced random unions still create linear-height trees.
const int NAIVE_MIXED_MAX_N = 10000;

double median(std::vector<double> values) {
    std::sort(values.begin(), values.end());
    const std::size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    return 0.5 * (values[mid - 1] + values[mid]);
}

struct ModeSpec {
    std::string name;
    bool compression;
    UnionMode unionMode;
};

struct FindResult {
    std::string workload;
    int vertices;
    std::string mode;
    long long findCalls;
    long long totalFindHops;
    double avgHopsPerFind;
    double medianAvgFindNs;
    int finalComponents;
    std::string status;
};

FindResult runChain(int n, int queriesCount, int repeats, const ModeSpec& spec) {
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> pick(0, n - 1);
    std::vector<int> queries(static_cast<std::size_t>(queriesCount));
    for (int i = 0; i < queriesCount; ++i) {
        queries[static_cast<std::size_t>(i)] = pick(rng);
    }

    std::vector<double> avgNsSamples;
    long long hopsMeasured = 0;
    int finalComps = 0;

    for (int trial = -1; trial < repeats; ++trial) {
        UnionFind sets(n, spec.compression, spec.unionMode);
        // Under Naive (parent[secondRoot] = firstRoot), unite(i, i-1) builds chain 0->1->...->n-1.
        for (int i = 1; i < n; ++i) {
            sets.unite(i, i - 1);
        }
        if (sets.getComponentCount() != 1) {
            throw std::runtime_error("Chain build failed to produce 1 component.");
        }
        sets.resetFindHops();

        volatile int sink = 0;
        auto start = Clock::now();
        for (int i = 0; i < queriesCount; ++i) {
            sink += sets.findRoot(queries[static_cast<std::size_t>(i)]);
        }
        double totalNs = std::chrono::duration<double, std::nano>(Clock::now() - start).count();
        (void)sink;

        if (trial == 0) {
            hopsMeasured = sets.getTotalFindHops();
            finalComps = sets.getComponentCount();
        }
        if (trial >= 0) {
            avgNsSamples.push_back(totalNs / static_cast<double>(queriesCount));
        }
    }

    FindResult r;
    r.workload = "adversarial_chain";
    r.vertices = n;
    r.mode = spec.name;
    r.findCalls = queriesCount;
    r.totalFindHops = hopsMeasured;
    r.avgHopsPerFind = static_cast<double>(hopsMeasured) / static_cast<double>(queriesCount);
    r.medianAvgFindNs = median(avgNsSamples);
    r.finalComponents = finalComps;
    r.status = "OK";
    return r;
}

FindResult runBinomial(int n, int queriesCount, int repeats, const ModeSpec& spec) {
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> pick(0, n - 1);
    std::vector<int> queries(static_cast<std::size_t>(queriesCount));
    for (int i = 0; i < queriesCount; ++i) {
        queries[static_cast<std::size_t>(i)] = pick(rng);
    }

    std::vector<double> avgNsSamples;
    long long hopsMeasured = 0;
    int finalComps = 0;

    for (int trial = -1; trial < repeats; ++trial) {
        UnionFind sets(n, spec.compression, spec.unionMode);
        // Pairwise merging creates depth floor(log2(n)) even with Union-by-Rank.
        for (int step = 1; step < n; step *= 2) {
            for (int first = 0; first + step < n; first += 2 * step) {
                sets.unite(first, first + step);
            }
        }
        if (sets.getComponentCount() != 1) {
            throw std::runtime_error("Binomial tree build failed to produce 1 component.");
        }
        sets.resetFindHops();

        volatile int sink = 0;
        auto start = Clock::now();
        for (int i = 0; i < queriesCount; ++i) {
            sink += sets.findRoot(queries[static_cast<std::size_t>(i)]);
        }
        double totalNs = std::chrono::duration<double, std::nano>(Clock::now() - start).count();
        (void)sink;

        if (trial == 0) {
            hopsMeasured = sets.getTotalFindHops();
            finalComps = sets.getComponentCount();
        }
        if (trial >= 0) {
            avgNsSamples.push_back(totalNs / static_cast<double>(queriesCount));
        }
    }

    FindResult r;
    r.workload = "binomial_tree";
    r.vertices = n;
    r.mode = spec.name;
    r.findCalls = queriesCount;
    r.totalFindHops = hopsMeasured;
    r.avgHopsPerFind = static_cast<double>(hopsMeasured) / static_cast<double>(queriesCount);
    r.medianAvgFindNs = median(avgNsSamples);
    r.finalComponents = finalComps;
    r.status = "OK";
    return r;
}

FindResult runKruskalMixed(int n, int repeats, const ModeSpec& spec, int& expectedCompsOut) {
    const int numOps = 4 * n;
    if (spec.unionMode == UnionMode::Naive && !spec.compression && n > NAIVE_MIXED_MAX_N) {
        FindResult skipped;
        skipped.workload = "kruskal_mixed_4n";
        skipped.vertices = n;
        skipped.mode = spec.name;
        skipped.findCalls = 2LL * numOps;
        skipped.totalFindHops = -1;
        skipped.avgHopsPerFind = -1.0;
        skipped.medianAvgFindNs = -1.0;
        skipped.finalComponents = expectedCompsOut;
        skipped.status = "SKIPPED_QUADRATIC_TIME";
        return skipped;
    }

    std::mt19937 rng(123);
    std::uniform_int_distribution<int> pick(0, n - 1);
    std::vector<std::pair<int, int>> pairs;
    pairs.reserve(static_cast<std::size_t>(numOps));
    for (int i = 0; i < numOps; ++i) {
        pairs.push_back(std::make_pair(pick(rng), pick(rng)));
    }

    std::vector<double> avgNsSamples;
    long long hopsMeasured = 0;
    int finalComps = 0;

    for (int trial = -1; trial < repeats; ++trial) {
        UnionFind sets(n, spec.compression, spec.unionMode);
        sets.resetFindHops();

        int merged = 0;
        auto start = Clock::now();
        for (int i = 0; i < numOps; ++i) {
            if (sets.unite(pairs[static_cast<std::size_t>(i)].first,
                           pairs[static_cast<std::size_t>(i)].second)) {
                ++merged;
            }
        }
        double totalNs = std::chrono::duration<double, std::nano>(Clock::now() - start).count();
        (void)merged;

        if (trial == 0) {
            hopsMeasured = sets.getTotalFindHops();
            finalComps = sets.getComponentCount();
        }
        if (trial >= 0) {
            // Each unite() executes 2 findRoot() calls.
            avgNsSamples.push_back(totalNs / static_cast<double>(2LL * numOps));
        }
    }

    if (expectedCompsOut < 0) {
        expectedCompsOut = finalComps;
    } else if (finalComps != expectedCompsOut) {
        throw std::runtime_error("Component count mismatch across UnionFind modes.");
    }

    FindResult r;
    r.workload = "kruskal_mixed_4n";
    r.vertices = n;
    r.mode = spec.name;
    r.findCalls = 2LL * numOps;
    r.totalFindHops = hopsMeasured;
    r.avgHopsPerFind = static_cast<double>(hopsMeasured) / static_cast<double>(2LL * numOps);
    r.medianAvgFindNs = median(avgNsSamples);
    r.finalComponents = finalComps;
    r.status = "OK";
    return r;
}

void writeHeader(std::ostream& out) {
    out << "workload,vertices,mode,find_calls,total_find_hops,avg_hops_per_find,median_avg_find_ns,final_components,status\n";
}

void writeRow(std::ostream& out, const FindResult& r) {
    out << r.workload << ',' << r.vertices << ',' << r.mode << ','
        << r.findCalls << ',';
    if (r.totalFindHops < 0) {
        out << "NA,NA,NA,";
    } else {
        out << r.totalFindHops << ','
            << std::fixed << std::setprecision(4) << r.avgHopsPerFind << ','
            << std::fixed << std::setprecision(2) << r.medianAvgFindNs << ',';
    }
    if (r.finalComponents < 0) {
        out << "NA,";
    } else {
        out << r.finalComponents << ',';
    }
    out << r.status << '\n';
}
} // namespace

int main(int argc, char** argv) {
    try {
        std::string csvPath;
        int repeats = 5;
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--repeats" && i + 1 < argc) {
                repeats = std::stoi(argv[++i]);
            } else if (arg == "--help" || arg == "-h") {
                std::cout << "Usage: DSA_find_benchmark [output.csv] [--repeats 5]\n";
                return 0;
            } else if (arg[0] != '-') {
                csvPath = arg;
            } else {
                throw std::invalid_argument("Unknown argument: " + arg);
            }
        }

        std::ofstream file;
        if (!csvPath.empty()) {
            file.open(csvPath.c_str());
            if (!file) {
                throw std::runtime_error("Cannot open output CSV: " + csvPath);
            }
        }

        const int sizes[] = {1000, 5000, 10000, 50000, 100000};
        const ModeSpec modes[] = {
            {"ByRank+PC", true, UnionMode::ByRank},
            {"ByRank", false, UnionMode::ByRank},
            {"Naive", false, UnionMode::Naive}
        };

        writeHeader(std::cout);
        if (file) writeHeader(file);

        // 1. Adversarial chain (1,000 queries -> Naive runs cleanly up to n=100,000)
        for (std::size_t si = 0; si < sizeof(sizes) / sizeof(sizes[0]); ++si) {
            for (std::size_t mi = 0; mi < 3; ++mi) {
                FindResult r = runChain(sizes[si], 1000, repeats, modes[mi]);
                writeRow(std::cout, r);
                if (file) { writeRow(file, r); file.flush(); }
            }
        }

        // 2. Binomial tree (100,000 queries -> exposes log2(n) vs O(alpha(n)))
        for (std::size_t si = 0; si < sizeof(sizes) / sizeof(sizes[0]); ++si) {
            for (std::size_t mi = 0; mi < 3; ++mi) {
                FindResult r = runBinomial(sizes[si], 100000, repeats, modes[mi]);
                writeRow(std::cout, r);
                if (file) { writeRow(file, r); file.flush(); }
            }
        }

        // 3. Kruskal-like mixed 4n random unions (ByRank+PC & ByRank run first to set expectedComps)
        for (std::size_t si = 0; si < sizeof(sizes) / sizeof(sizes[0]); ++si) {
            int expectedComps = -1;
            for (std::size_t mi = 0; mi < 3; ++mi) {
                FindResult r = runKruskalMixed(sizes[si], repeats, modes[mi], expectedComps);
                writeRow(std::cout, r);
                if (file) { writeRow(file, r); file.flush(); }
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "find_benchmark error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
