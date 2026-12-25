
#include "Benchmark.h"
#include "Graph.h"
#include "Scheduler.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <cmath>

using namespace std;

static vector<vector<int>> generateGraph(int n, int family, mt19937& rng, int& edgeCount) {
    vector<vector<int>> graph(n);
    uniform_real_distribution<double> dist(0.0, 1.0);
    edgeCount = 0;

    int numGroups = (n >= 4) ? 4 : 2;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            bool connect = false;
            if (family == 0) {
                connect = (dist(rng) < 0.25);
            } else if (family == 1) {
                double p = ((i % numGroups) == (j % numGroups)) ? 0.60 : 0.05;
                connect = (dist(rng) < p);
            } else {
                connect = true;
            }

            if (connect) {
                graph[i].push_back(j);
                graph[j].push_back(i);
                edgeCount++;
            }
        }
    }
    return graph;
}

static double calcMean(const vector<double>& vals) {
    double sum = 0.0;
    for (size_t i = 0; i < vals.size(); i++) sum += vals[i];
    return vals.empty() ? 0.0 : sum / vals.size();
}

static double calcStdDev(const vector<double>& vals, double mean) {
    if (vals.size() <= 1) return 0.0;
    double sqSum = 0.0;
    for (size_t i = 0; i < vals.size(); i++) {
        double diff = vals[i] - mean;
        sqSum += diff * diff;
    }
    return sqrt(sqSum / (vals.size() - 1));
}

static double calcMin(const vector<double>& vals) {
    double m = vals[0];
    for (size_t i = 1; i < vals.size(); i++) if (vals[i] < m) m = vals[i];
    return m;
}

static double calcMax(const vector<double>& vals) {
    double m = vals[0];
    for (size_t i = 1; i < vals.size(); i++) if (vals[i] > m) m = vals[i];
    return m;
}

static void writeScalabilityRow(ofstream& csv, bool hasCsv,
                                const string& familyName, int n, double avgEdges,
                                const string& algoName,
                                const vector<double>& times,
                                const vector<double>& slots,
                                double theoOps) {
    double avgT = calcMean(times);
    double stdT = calcStdDev(times, avgT);
    double minT = calcMin(times);
    double maxT = calcMax(times);

    double avgS = calcMean(slots);
    double stdS = calcStdDev(slots, avgS);
    double minS = calcMin(slots);
    double maxS = calcMax(slots);

    cout << "| " << left << setw(11) << familyName
         << " | " << left << setw(4) << n
         << " | " << left << setw(12) << algoName
         << " | " << fixed << setprecision(4) << setw(8) << avgT
         << " | " << setw(8) << stdT
         << " | " << setprecision(2) << setw(6) << avgS
         << " | " << setw(6) << minS << "-" << setw(5) << maxS << " |\n";

    if (hasCsv) {
        csv << familyName << "," << n << "," << fixed << setprecision(2) << avgEdges << ","
            << algoName << "," << setprecision(6)
            << avgT << "," << stdT << "," << minT << "," << maxT << ","
            << setprecision(3)
            << avgS << "," << stdS << "," << minS << "," << maxS << ","
            << setprecision(2) << theoOps << "\n";
    }
}

void runExperimentSuite() {
    vector<string> families = {"Random", "Structured", "WorstCase"};
    vector<int> sizes = {25, 50, 100, 200, 400};
    int repeats = 5;

    ofstream scalCsv("results/scalability_results.csv");
    bool hasScalCsv = scalCsv.is_open();
    if (hasScalCsv) {
        scalCsv << "family,n,avg_edges,algorithm,avg_time_ms,std_time_ms,min_time_ms,max_time_ms,"
                << "avg_slots,std_slots,min_slots,max_slots,theo_ops\n";
    } else {
        cout << "\n[Warning] Could not open results/scalability_results.csv. Run from project root folder.\n";
    }

    cout << "\n=========================================================================================\n";
    cout << "  EXPERIMENT 1: SCALABILITY (Basic Greedy vs Welsh-Powell | 3 Families | 5 Repeats)\n";
    cout << "=========================================================================================\n";
    cout << "| Family      | n    | Algorithm    | Avg (ms) | Std (ms) | Avg Sl | Min-Max Sl   |\n";
    cout << "+-------------+------+--------------+----------+----------+--------+--------------+\n";

    for (int f = 0; f < 3; f++) {
        for (size_t sIdx = 0; sIdx < sizes.size(); sIdx++) {
            int n = sizes[sIdx];
            vector<double> gTimes, gSlots, wpTimes, wpSlots, edgeVals;

            for (int rep = 0; rep < repeats; rep++) {
                mt19937 rng(1000 + f * 1000 + n * 10 + rep);
                int edges = 0;
                vector<vector<int>> graph = generateGraph(n, f, rng, edges);
                edgeVals.push_back((double)edges);

                vector<int> slotG, slotWP;

                auto t1 = chrono::steady_clock::now();
                int sG = basicGreedy(n, graph, slotG);
                auto t2 = chrono::steady_clock::now();
                double msG = chrono::duration<double, milli>(t2 - t1).count();

                auto t3 = chrono::steady_clock::now();
                int sWP = welshPowell(n, graph, slotWP);
                auto t4 = chrono::steady_clock::now();
                double msWP = chrono::duration<double, milli>(t4 - t3).count();

                if (!isValidColoring(graph, slotG, sG) || !isValidColoring(graph, slotWP, sWP)) {
                    cout << "[ERROR] Invalid coloring detected!\n";
                }

                gTimes.push_back(msG);
                gSlots.push_back((double)sG);
                wpTimes.push_back(msWP);
                wpSlots.push_back((double)sWP);
            }

            double avgEdges = calcMean(edgeVals);
            double theoGreedy = n + avgEdges;
            double theoWP = n * log2((double)n) + avgEdges;

            writeScalabilityRow(scalCsv, hasScalCsv, families[f], n, avgEdges,
                                "BasicGreedy", gTimes, gSlots, theoGreedy);
            writeScalabilityRow(scalCsv, hasScalCsv, families[f], n, avgEdges,
                                "WelshPowell", wpTimes, wpSlots, theoWP);
        }
    }
    cout << "+-------------+------+--------------+----------+----------+--------+--------------+\n";
    if (hasScalCsv) {
        scalCsv.close();
        cout << "  Saved: results/scalability_results.csv\n";
    }

    vector<int> smallSizes = {4, 6, 8, 10};
    ofstream valCsv("results/validation_results.csv");
    bool hasValCsv = valCsv.is_open();
    if (hasValCsv) {
        valCsv << "family,n,avg_edges,avg_greedy_slots,avg_wp_slots,avg_exact_slots,avg_bt_time_ms,all_valid\n";
    }

    cout << "\n=========================================================================================\n";
    cout << "  EXPERIMENT 2: OPTIMALITY VALIDATION (Against Exact Backtracking Baseline)\n";
    cout << "=========================================================================================\n";
    cout << "| Family      | n    | Avg Greedy | Avg WP  | Exact (BT) | BT Time(ms) | All Valid |\n";
    cout << "+-------------+------+------------+---------+------------+-------------+-----------+\n";

    for (int f = 0; f < 3; f++) {
        for (size_t sIdx = 0; sIdx < smallSizes.size(); sIdx++) {
            int n = smallSizes[sIdx];
            vector<double> gS, wpS, btS, btT, edgeVals;
            bool allValid = true;

            for (int rep = 0; rep < repeats; rep++) {
                mt19937 rng(5000 + f * 1000 + n * 10 + rep);
                int edges = 0;
                vector<vector<int>> graph = generateGraph(n, f, rng, edges);
                edgeVals.push_back((double)edges);

                vector<int> slotG, slotWP, slotBT;
                int sG = basicGreedy(n, graph, slotG);
                int sWP = welshPowell(n, graph, slotWP);

                auto t1 = chrono::steady_clock::now();
                int sBT = backtrackingExact(n, graph, slotBT);
                auto t2 = chrono::steady_clock::now();
                double msBT = chrono::duration<double, milli>(t2 - t1).count();

                if (!isValidColoring(graph, slotG, sG) ||
                    !isValidColoring(graph, slotWP, sWP) ||
                    !isValidColoring(graph, slotBT, sBT)) {
                    allValid = false;
                }

                gS.push_back((double)sG);
                wpS.push_back((double)sWP);
                btS.push_back((double)sBT);
                btT.push_back(msBT);
            }

            double avgG = calcMean(gS);
            double avgWP = calcMean(wpS);
            double avgBT = calcMean(btS);
            double avgT = calcMean(btT);
            double avgE = calcMean(edgeVals);
            string validText = allValid ? "YES" : "NO";

            cout << "| " << left << setw(11) << families[f]
                 << " | " << left << setw(4) << n
                 << " | " << fixed << setprecision(2) << setw(10) << avgG
                 << " | " << setw(7) << avgWP
                 << " | " << setw(10) << avgBT
                 << " | " << setprecision(4) << setw(11) << avgT
                 << " | " << setw(9) << validText << " |\n";

            if (hasValCsv) {
                valCsv << families[f] << "," << n << "," << fixed << setprecision(2) << avgE << ","
                       << avgG << "," << avgWP << "," << avgBT << ","
                       << setprecision(6) << avgT << "," << validText << "\n";
            }
        }
    }
    cout << "+-------------+------+------------+---------+------------+-------------+-----------+\n";
    if (hasValCsv) {
        valCsv.close();
        cout << "  Saved: results/validation_results.csv\n";
    }

    cout.unsetf(ios::fixed);
    cout << setprecision(6);
    cout << "\nTip: Run 'python src/plot_results.py' to generate report plots inside results/.\n";
}
