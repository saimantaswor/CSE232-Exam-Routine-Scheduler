#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include "Course.h"

using namespace std;


bool hasConflict(const Course& a, const Course& b);


vector<vector<int>> buildGraph(const vector<Course>& courses);


bool isValidColoring(const vector<vector<int>>& graph, const vector<int>& slot, int totalSlots);

#endif
