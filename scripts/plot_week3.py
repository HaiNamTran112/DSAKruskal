import csv
import os
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

os.makedirs("output/week3_plots", exist_ok=True)


def read_csv(path):
    with open(path, newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def to_float(val):
    return None if val in ("NA", "", None) else float(val)


if os.path.exists("output/week3_crossover.csv"):
    rows = read_csv("output/week3_crossover.csv")
    for target_n in (2000, 5000):
        sub = [r for r in rows if int(r["vertices"]) == target_n]
        if not sub:
            continue
        dens = [float(r["density_pct"]) for r in sub]
        k_std = [to_float(r["kruskal_std_total_ms"]) for r in sub]
        k_rad = [to_float(r["kruskal_radix_total_ms"]) for r in sub]
        p_heap_tot = [to_float(r["prim_heap_total_ms"]) for r in sub]
        p_mat_tot = [to_float(r["prim_matrix_total_ms"]) for r in sub]
        p_heap_core = [to_float(r["prim_heap_solve_ms"]) for r in sub]
        p_mat_core = [to_float(r["prim_matrix_solve_ms"]) for r in sub]

        fig, axes = plt.subplots(1, 2, figsize=(13, 5))
        axes[0].plot(dens, k_std, "o-", linewidth=2, label="Kruskal (std::sort)")
        axes[0].plot(dens, k_rad, "s--", linewidth=2, label="Kruskal (LSD Radix)")
        axes[0].plot(dens, p_heap_tot, "^-", linewidth=2, label="Prim-Heap (build + solve)")
        axes[0].plot(dens, p_mat_tot, "d-", linewidth=2, label="Prim-Matrix (build + solve)")
        axes[0].set_title(f"End-to-End Runtime vs Density (V = {target_n})")
        axes[0].set_xlabel("Graph Density (%)")
        axes[0].set_ylabel("Median Time (ms)")
        axes[0].grid(True, alpha=0.3)
        axes[0].legend()

        axes[1].plot(dens, k_std, "o-", linewidth=2, label="Kruskal (std::sort + DSU)")
        axes[1].plot(dens, k_rad, "s--", linewidth=2, label="Kruskal (Radix + DSU)")
        axes[1].plot(dens, p_heap_core, "^-", linewidth=2, label="Prim-Heap (solve only)")
        axes[1].plot(dens, p_mat_core, "d-", linewidth=2, label="Prim-Matrix (solve only)")
        axes[1].set_title(f"Core Solver Runtime vs Density (V = {target_n})")
        axes[1].set_xlabel("Graph Density (%)")
        axes[1].set_ylabel("Median Time (ms)")
        axes[1].grid(True, alpha=0.3)
        axes[1].legend()

        plt.tight_layout()
        plt.savefig(f"output/week3_plots/crossover_n{target_n}.png", dpi=160)
        plt.close()


if os.path.exists("output/week3_find_benchmark.csv"):
    rows = read_csv("output/week3_find_benchmark.csv")
    workloads = ["adversarial_chain", "binomial_tree", "kruskal_mixed_4n"]
    titles = [
        "Adversarial Chain (1k finds)",
        "Binomial Tree (100k finds)",
        "Kruskal-like Mixed 4n Unions",
    ]
    fig, axes = plt.subplots(1, 3, figsize=(15, 4.6))
    for ax, wl, title in zip(axes, workloads, titles):
        for mode, style in [("Naive", "o-"), ("ByRank", "s-"), ("ByRank+PC", "^-")]:
            sub = [r for r in rows if r["workload"] == wl and r["mode"] == mode and r["avg_hops_per_find"] != "NA"]
            xs = [int(r["vertices"]) for r in sub]
            ys = [float(r["avg_hops_per_find"]) for r in sub]
            ax.plot(xs, ys, style, linewidth=2, label=mode)
        ax.set_xscale("log")
        if wl in ("adversarial_chain", "kruskal_mixed_4n"):
            ax.set_yscale("log")
        ax.set_title(title)
        ax.set_xlabel("Vertices n (log scale)")
        ax.set_ylabel("Avg Hops / findRoot()")
        ax.grid(True, alpha=0.3)
        ax.legend()
    plt.tight_layout()
    plt.savefig("output/week3_plots/find_hops_tarjan.png", dpi=160)
    plt.close()


if os.path.exists("output/week3_mst_benchmark.csv"):
    rows = read_csv("output/week3_mst_benchmark.csv")
    labels = [r["case"] for r in rows]
    std_s = [float(r["kruskal_std_sort_ms"]) for r in rows]
    rad_s = [float(r["kruskal_radix_sort_ms"]) for r in rows]
    x = range(len(labels))
    w = 0.36
    plt.figure(figsize=(10.5, 5))
    plt.bar([i - w / 2 for i in x], std_s, width=w, label="std::sort (O(E log E))")
    plt.bar([i + w / 2 for i in x], rad_s, width=w, label="LSD Radix Sort (O(E))")
    plt.xticks(list(x), labels, rotation=20, ha="right")
    plt.ylabel("Median Sort Time (ms, log scale)")
    plt.title("Week 3 Optimization: Edge Sorting Time (std::sort vs LSD Radix Sort)")
    plt.yscale("log")
    plt.grid(True, axis="y", alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig("output/week3_plots/radix_vs_stdsort.png", dpi=160)
    plt.close()

    # Plot 4: Random Dense (V=2000, d=90%) vs Adversarial Dense (V=2000, d=100%)
    adv_row = next((r for r in rows if r["case"] == "n2k_adversarial_dense"), None)
    rnd_row = None
    if os.path.exists("output/week3_crossover.csv"):
        crows = read_csv("output/week3_crossover.csv")
        rnd_row = next((r for r in crows if r["case"] == "n2k_d90.0pct"), None)

    if adv_row and rnd_row:
        algos = ["Kruskal\n(std::sort)", "Kruskal\n(Radix)", "Prim-Heap\n(solve)", "Prim-Matrix\n(solve)"]
        rnd_vals = [
            float(rnd_row["kruskal_std_total_ms"]),
            float(rnd_row["kruskal_radix_total_ms"]),
            float(rnd_row["prim_heap_solve_ms"]),
            float(rnd_row["prim_matrix_solve_ms"]),
        ]
        adv_vals = [
            float(adv_row["kruskal_std_total_ms"]),
            float(adv_row["kruskal_radix_total_ms"]),
            float(adv_row["prim_heap_solve_ms"]),
            float(adv_row["prim_matrix_solve_ms"]),
        ]
        xi = range(len(algos))
        bw = 0.35
        plt.figure(figsize=(9.5, 4.8))
        plt.bar([i - bw / 2 for i in xi], rnd_vals, width=bw, label="Random Dense (V=2000, d=90%, E=1.80M)")
        plt.bar([i + bw / 2 for i in xi], adv_vals, width=bw, label="Adversarial Dense (V=2000, d=100%, E=2.00M)")
        plt.xticks(list(xi), algos)
        plt.ylabel("Median Runtime (ms)")
        plt.title("Expected-Case vs Worst-Case Dense Graph: Prim-Heap Collapses Under Adversarial Weights")
        plt.grid(True, axis="y", alpha=0.3)
        plt.legend()
        plt.tight_layout()
        plt.savefig("output/week3_plots/adversarial_vs_random_dense.png", dpi=160)
        plt.close()

print("Saved Week 3 charts in output/week3_plots/")
