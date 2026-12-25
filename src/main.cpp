#include "UI.h"
#include "Benchmark.h"
#include "PlotResults.h"
#include <iostream>

using namespace std;

int main() {
    // main menu loop, keeps running until user picks Exit
    while (true) {
        cout << "\n==========================================================\n";
        cout << "       UNIVERSITY EXAM ROUTINE & CONFLICT SCHEDULER       \n";
        cout << "==========================================================\n";
        cout << "  1. Run Sample Dataset (Basic Greedy + Rooms)\n";
        cout << "  2. Run Sample Dataset (Welsh-Powell + Rooms)\n";
        cout << "  3. Run Sample Dataset (Exact Backtracking + Rooms)\n";
        cout << "  4. Enter Courses Manually (Welsh-Powell)\n";
        cout << "  5. Run Full Experiment Suite (3 Families, Save CSV)\n";
        cout << "  6. Generate SVG Plots from Results CSV\n";
        cout << "  7. Exit\n";
        cout << "----------------------------------------------------------\n";
        cout << "  Enter Choice: ";

        int choice;
        if (!(cin >> choice)) break;

        if (choice == 1) showRoutine(loadSampleData(), 1);
        else if (choice == 2) showRoutine(loadSampleData(), 2);
        else if (choice == 3) showRoutine(loadSampleData(), 3);
        else if (choice == 4) showRoutine(inputCourses(), 2);
        else if (choice == 5) runExperimentSuite();
        else if (choice == 6) generatePlots();
        else if (choice == 7) {
            cout << "\nProgram Closed.\n";
            break;
        } else {
            cout << "\nWrong choice! Please enter 1 to 7.\n";
        }
    }
    return 0;
}
