#include "Graph.h"

using namespace std;


bool hasConflict(const Course& a, const Course& b) {
    for (size_t i = 0; i < a.students.size(); i++) {
        for (size_t j = 0; j < b.students.size(); j++) {
            if (a.students[i] == b.students[j]) return true;
        }
    }
    return false;
}


vector<vector<int>> buildGraph(const vector<Course>& courses) {
    int n = (int)courses.size();
    vector<vector<int>> graph(n);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (hasConflict(courses[i], courses[j])) {
                graph[i].push_back(j);
                graph[j].push_back(i);
            }
        }
    }
    return graph;
}


bool isValidColoring(const vector<vector<int>>& graph, const vector<int>& slot, int totalSlots) {
    int n = (int)graph.size();
    for (int u = 0; u < n; u++) {
        if (slot[u] < 0 || slot[u] >= totalSlots) return false;
        for (size_t j = 0; j < graph[u].size(); j++) {
            int nb = graph[u][j];
            if (slot[u] == slot[nb]) return false;
        }
    }
    return true;
}
