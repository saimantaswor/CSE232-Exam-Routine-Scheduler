#ifndef UI_H
#define UI_H

#include <string>
#include <vector>
#include "Course.h"

using namespace std;

string getShiftText(int slotIndex);
void showRoutine(const vector<Course>& courses, int algoType);
vector<Course> loadSampleData();
vector<Course> inputCourses();

#endif
