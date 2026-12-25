#include "Scheduler.h"
#include <algorithm>

using namespace std;


int basicGreedy(int n, const vector<vector<int>>& graph, vector<int>& slot) {
    if (n <= 0) {
        slot.clear();
        return 0;
    }

    slot.assign(n, -1);
    vector<bool> used(n, false);
    int maxSlot = 0;

    for (int i = 0; i < n; i++) {
        for (size_t j = 0; j < graph[i].size(); j++) {
            int nb = graph[i][j];
            if (slot[nb] != -1) used[slot[nb]] = true;
        }

        int color = 0;
        while (used[color]) color++;
        slot[i] = color;
        if (color > maxSlot) maxSlot = color;

       
        for (size_t j = 0; j < graph[i].size(); j++) {
            int nb = graph[i][j];
            if (slot[nb] != -1) used[slot[nb]] = false;
        }
    }
    return maxSlot + 1;
}


int welshPowell(int n, const vector<vector<int>>& graph, vector<int>& slot) {
    if (n <= 0) {
        slot.clear();
        return 0;
    }

    slot.assign(n, -1);
    vector<pair<int, int>> deg(n);
    for (int i = 0; i < n; i++) {
        deg[i] = {(int)graph[i].size(), i};
    }
    sort(deg.rbegin(), deg.rend());

    vector<bool> used(n, false);
    int maxSlot = 0;

    for (int k = 0; k < n; k++) {
        int u = deg[k].second;
        for (size_t j = 0; j < graph[u].size(); j++) {
            int nb = graph[u][j];
            if (slot[nb] != -1) used[slot[nb]] = true;
        }

        int color = 0;
        while (used[color]) color++;
        slot[u] = color;
        if (color > maxSlot) maxSlot = color;

        for (size_t j = 0; j < graph[u].size(); j++) {
            int nb = graph[u][j];
            if (slot[nb] != -1) used[slot[nb]] = false;
        }
    }
    return maxSlot + 1;
}


static bool canColor(int u, int maxColors, int usedSoFar,
                     const vector<vector<int>>& graph, vector<int>& slot) {
    if (u == (int)graph.size()) return true;

    int limit = (usedSoFar + 1 < maxColors) ? (usedSoFar + 1) : maxColors;
    for (int c = 0; c < limit; c++) {
        bool safe = true;
        for (size_t j = 0; j < graph[u].size(); j++) {
            if (slot[graph[u][j]] == c) {
                safe = false;
                break;
            }
        }
        if (safe) {
            slot[u] = c;
            int nextUsed = (c == usedSoFar) ? (usedSoFar + 1) : usedSoFar;
            if (canColor(u + 1, maxColors, nextUsed, graph, slot)) return true;
            slot[u] = -1;
        }
    }
    return false;
}


int backtrackingExact(int n, const vector<vector<int>>& graph, vector<int>& slot) {
    if (n <= 0) {
        slot.clear();
        return 0;
    }

    for (int k = 1; k <= n; k++) {
        slot.assign(n, -1);
        if (canColor(0, k, 0, graph, slot)) return k;
    }
    return n;
}
