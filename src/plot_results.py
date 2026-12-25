
import csv
import os
from collections import defaultdict
import matplotlib.pyplot as plt

def load_scalability(path):
    data = defaultdict(lambda: defaultdict(list))
    with open(path, "r") as f:
        reader = csv.DictReader(f)
        for row in reader:
            fam = row["family"]
            algo = row["algorithm"]
            data[fam][algo].append({
                "n": int(row["n"]),
                "avg_time": float(row["avg_time_ms"]),
                "std_time": float(row["std_time_ms"]),
                "avg_slots": float(row["avg_slots"]),
                "std_slots": float(row["std_slots"]),
                "theo_ops": float(row["theo_ops"]),
            })
    return data

def load_validation(path):
    data = defaultdict(list)
    with open(path, "r") as f:
        reader = csv.DictReader(f)
        for row in reader:
            data[row["family"]].append({
                "n": int(row["n"]),
                "greedy": float(row["avg_greedy_slots"]),
                "wp": float(row["avg_wp_slots"]),
                "exact": float(row["avg_exact_slots"]),
            })
    return data

def main():
    scal_path = "results/scalability_results.csv"
    val_path = "results/validation_results.csv"

    if not os.path.exists(scal_path) or not os.path.exists(val_path):
        print("CSV files not found! Run the C++ program and choose option 5 first.")
        return

    families = ["Random", "Structured", "WorstCase"]
    scal = load_scalability(scal_path)
    val = load_validation(val_path)

    fig, axes = plt.subplots(1, 3, figsize=(15, 4.5))
    for i, fam in enumerate(families):
        ax = axes[i]
        for algo, label, marker in [("BasicGreedy", "Basic Greedy", "o"),
                                    ("WelshPowell", "Welsh-Powell", "s")]:
            rows = scal[fam][algo]
            ns = [r["n"] for r in rows]
            ts = [r["avg_time"] for r in rows]
            es = [r["std_time"] for r in rows]
            ax.errorbar(ns, ts, yerr=es, marker=marker, capsize=4, label=label)

            if algo == "WelshPowell" and rows[-1]["theo_ops"] > 0 and ts[-1] > 0:
                scale = ts[-1] / rows[-1]["theo_ops"]
                theo_y = [r["theo_ops"] * scale for r in rows]
                ax.plot(ns, theo_y, linestyle="--", color="gray", label="Scaled O(V log V + E)")

        ax.set_title(f"{fam} Graph")
        ax.set_xlabel("Number of Courses (V)")
        ax.set_ylabel("Average Runtime (ms)")
        ax.legend()
        ax.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig("results/runtime_vs_size.png", dpi=200)
    plt.close()

    fig, axes = plt.subplots(1, 3, figsize=(15, 4.5))
    for i, fam in enumerate(families):
        ax = axes[i]
        for algo, label, marker in [("BasicGreedy", "Basic Greedy", "o"),
                                    ("WelshPowell", "Welsh-Powell", "s")]:
            rows = scal[fam][algo]
            ns = [r["n"] for r in rows]
            ss = [r["avg_slots"] for r in rows]
            es = [r["std_slots"] for r in rows]
            ax.errorbar(ns, ss, yerr=es, marker=marker, capsize=4, label=label)
        ax.set_title(f"{fam} Graph")
        ax.set_xlabel("Number of Courses (V)")
        ax.set_ylabel("Exam Slots Used (count)")
        ax.legend()
        ax.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig("results/slots_vs_size.png", dpi=200)
    plt.close()

    fig, axes = plt.subplots(1, 3, figsize=(15, 4.5))
    for i, fam in enumerate(families):
        ax = axes[i]
        rows = val[fam]
        ns = [r["n"] for r in rows]
        ax.plot(ns, [r["greedy"] for r in rows], marker="o", label="Basic Greedy")
        ax.plot(ns, [r["wp"] for r in rows], marker="s", label="Welsh-Powell")
        ax.plot(ns, [r["exact"] for r in rows], marker="^", linestyle="--", label="Exact Backtracking")
        ax.set_title(f"{fam} (Small n)")
        ax.set_xlabel("Number of Courses (V)")
        ax.set_ylabel("Average Exam Slots Used")
        ax.legend()
        ax.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig("results/optimality_validation.png", dpi=200)
    plt.close()

    print("Plots saved inside results/: runtime_vs_size.png, slots_vs_size.png, optimality_validation.png")

if __name__ == "__main__":
    main()
