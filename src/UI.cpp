#include "UI.h"
#include "Graph.h"
#include "Scheduler.h"
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

string getShiftText(int slotIndex) {
    int day = (slotIndex / 2) + 1;
    if (slotIndex % 2 == 0) return "Day " + to_string(day) + " - Morning (10:00 AM)";
    return "Day " + to_string(day) + " - Afternoon (02:00 PM)";
}

void showRoutine(const vector<Course>& courses, int algoType) {
    int n = (int)courses.size();
    if (n == 0) {
        cout << "\nNo courses to schedule.\n";
        return;
    }

    if (algoType == 3 && n > 12) {
        cout << "\n[Note] Backtracking is limited to <= 12 courses. Switching to Welsh-Powell.\n";
        algoType = 2;
    }

    vector<vector<int>> graph = buildGraph(courses);
    vector<int> slot;
    int totalSlots = 0;
    string algoName = "";

    if (algoType == 1) {
        totalSlots = basicGreedy(n, graph, slot);
        algoName = "Basic Greedy";
    } else if (algoType == 2) {
        totalSlots = welshPowell(n, graph, slot);
        algoName = "Welsh-Powell";
    } else {
        totalSlots = backtrackingExact(n, graph, slot);
        algoName = "Backtracking";
    }

    cout << "\n========================================================================================================\n";
    cout << "  STEP 1: REGISTERED COURSES & CONFLICTS (" << algoName << ")\n";
    cout << "========================================================================================================\n";
    for (int i = 0; i < n; i++) {
        cout << "  " << left << setw(8) << courses[i].code << " -> Students: ";
        string stList = "";
        for (size_t j = 0; j < courses[i].students.size(); j++) {
            if (j > 0) stList += ", ";
            stList += courses[i].students[j];
        }
        cout << left << setw(28) << stList << " | Clashes with " << graph[i].size() << " course(s)\n";
    }

    cout << "\n+-------------------------------------------------------------------------------------------------------+\n";
    cout << "|  STEP 2: FINAL CLASH-FREE EXAM ROUTINE (" << left << setw(13) << algoName
         << "| Total Slots: " << left << setw(33) << (to_string(totalSlots) + ")") << "|\n";
    cout << "+-----------+------------------------------+------------------------+---------------+-------------------+\n";
    cout << "| Exam Slot | Date & Time Shift            | Scheduled Courses      | Assigned Room | Students Appearing|\n";
    cout << "+-----------+------------------------------+------------------------+---------------+-------------------+\n";

    vector<string> rooms = {"Room 301", "Room 302", "Room 303", "Room 304", "Room 305"};
    for (int s = 0; s < totalSlots; s++) {
        string slotName = "Slot " + to_string(s + 1);
        string shiftInfo = getShiftText(s);
        string courseText = "";
        string roomText = "";
        vector<string> slotStudents;
        int roomIdx = 0;

        for (int i = 0; i < n; i++) {
            if (slot[i] == s) {
                if (!courseText.empty()) { courseText += ", "; roomText += ", "; }
                courseText += courses[i].code;
                roomText += rooms[roomIdx % rooms.size()];
                roomIdx++;
                for (size_t j = 0; j < courses[i].students.size(); j++) {
                    string id = courses[i].students[j];
                    bool added = false;
                    for (size_t k = 0; k < slotStudents.size(); k++) {
                        if (slotStudents[k] == id) { added = true; break; }
                    }
                    if (!added) slotStudents.push_back(id);
                }
            }
        }

        string studentText = "";
        for (size_t k = 0; k < slotStudents.size(); k++) {
            if (k > 0) studentText += ", ";
            studentText += slotStudents[k];
        }
        if (courseText.length() > 22) courseText = courseText.substr(0, 19) + "...";
        if (roomText.length() > 13) roomText = roomText.substr(0, 10) + "...";
        if (studentText.size() > 17) studentText = studentText.substr(0, 14) + "...";

        cout << "| " << left << setw(9) << slotName
             << " | " << left << setw(28) << shiftInfo
             << " | " << left << setw(22) << courseText
             << " | " << left << setw(13) << roomText
             << " | " << left << setw(17) << studentText << " |\n";
    }
    cout << "+-----------+------------------------------+------------------------+---------------+-------------------+\n";

    if (isValidColoring(graph, slot, totalSlots)) {
        cout << "  Verification: PASS (0 student conflicts found)\n";
    } else {
        cout << "  Verification: FAIL (conflict detected!)\n";
    }
}

vector<Course> loadSampleData() {
    ifstream in("data/sample_courses.txt");
    if (!in.is_open()) {
        cout << "\n[Note] data/sample_courses.txt not found. Using built-in default dataset.\n";
        return {
            {"CSE231", {"101", "102", "103", "104", "105"}},
            {"CSE232", {"102", "110"}},
            {"CSE101", {"108"}},
            {"CSE111", {"101", "102"}},
            {"CSE444", {"101"}},
            {"CSE333", {"101"}}
        };
    }

    int n;
    if (!(in >> n) || n <= 0) {
        cout << "\n[Error] Invalid format inside data/sample_courses.txt.\n";
        return {};
    }

    vector<Course> courses(n);
    for (int i = 0; i < n; i++) {
        int m;
        in >> courses[i].code >> m;
        if (m < 0) m = 0;
        courses[i].students.resize(m);
        for (int j = 0; j < m; j++) in >> courses[i].students[j];
    }
    return courses;
}

vector<Course> inputCourses() {
    int n;
    cout << "\nHow many courses? (recommended 5 to 10): ";
    cin >> n;
    if (n <= 0) return {};

    vector<Course> courses(n);
    for (int i = 0; i < n; i++) {
        cout << "\nCourse " << (i + 1) << " Code: ";
        cin >> courses[i].code;
        int m;
        cout << "How many students in " << courses[i].code << "?: ";
        cin >> m;
        if (m < 0) m = 0;
        courses[i].students.resize(m);
        cout << "Enter " << m << " Student IDs: ";
        for (int j = 0; j < m; j++) cin >> courses[i].students[j];
    }
    return courses;
}
