#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>

using namespace std;


int basicGreedy(int n, const vector<vector<int>>& graph, vector<int>& slot);


int welshPowell(int n, const vector<vector<int>>& graph, vector<int>& slot);


int backtrackingExact(int n, const vector<vector<int>>& graph, vector<int>& slot);

#endif
