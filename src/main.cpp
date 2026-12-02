#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// Structure to hold course code and enrolled student IDs
struct Course {
    string code;
    vector<string> students;
};

// Check if two courses share at least one common student
bool hasConflict(Course a, Course b) {
    for (int i = 0; i < a.students.size(); i++) {
        for (int j = 0; j < b.students.size(); j++) {
            if (a.students[i] == b.students[j]) {
                return true;
            }
        }
    }
    return false;
}

// Build an undirected conflict graph using adjacency list
vector<vector<int>> buildGraph(vector<Course> courses) {
    int n = courses.size();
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

// Assign minimum conflict-free exam slots using Basic Greedy Coloring
int basicGreedy(int n, vector<vector<int>> graph, vector<int>& slot) {
    slot.assign(n, -1);
    slot[0] = 0; // Assign first slot to the first course
    int maxSlot = 0;

    for (int i = 1; i < n; i++) {
        vector<bool> used(n, false);

        // Mark slots already taken by adjacent conflicting courses
        for (int j = 0; j < graph[i].size(); j++) {
            int neighbor = graph[i][j];
            if (slot[neighbor] != -1) {
                used[slot[neighbor]] = true;
            }
        }

        // Find the lowest available slot
        int color = 0;
        while (used[color] == true) {
            color++;
        }
        slot[i] = color;
        if (color > maxSlot) {
            maxSlot = color;
        }
    }
    return maxSlot + 1; // Return total slots needed
}

// Convert slot index into day and morning/afternoon shift
string getShiftText(int slotIndex) {
    int day = (slotIndex / 2) + 1;
    if (slotIndex % 2 == 0) {
        return "Day " + to_string(day) + " - Morning (10:00 AM)";
    } else {
        return "Day " + to_string(day) + " - Afternoon (02:00 PM)";
    }
}

// Display detected conflicts and final formatted exam routine
void showRoutine(vector<Course> courses) {
    int n = courses.size();
    vector<vector<int>> graph = buildGraph(courses);
    vector<int> slot;
    int totalSlots = basicGreedy(n, graph, slot);

    cout << "\n===================================================================================================\n";
    cout << "  STEP 1: REGISTERED COURSES & DETECTED CONFLICTS\n";
    cout << "===================================================================================================\n";
    for (int i = 0; i < n; i++) {
        cout << "  " << left << setw(8) << courses[i].code << " -> Students: ";
        string stList = "";
        for (int j = 0; j < courses[i].students.size(); j++) {
            if (j > 0) stList += ", ";
            stList += courses[i].students[j];
        }
        cout << left << setw(28) << stList << " | Clashes with " << graph[i].size() << " course(s)\n";
    }

    cout << "\n+---------------------------------------------------------------------------------------------------+\n";
    cout << "|  STEP 2: FINAL CLASH-FREE EXAM ROUTINE  (Total Slots Needed: " << left << setw(37) << (to_string(totalSlots) + ")") << "|\n";
    cout << "+-----------+------------------------------+--------------------------+-----------------------------+\n";
    cout << "| Exam Slot | Date & Time Shift            | Scheduled Courses        | Students Appearing          |\n";
    cout << "+-----------+------------------------------+--------------------------+-----------------------------+\n";

    for (int s = 0; s < totalSlots; s++) {
        string slotName = "Slot " + to_string(s + 1);
        string shiftInfo = getShiftText(s);
        string courseText = "";
        vector<string> slotStudents;

        for (int i = 0; i < n; i++) {
            if (slot[i] == s) {
                if (!courseText.empty()) courseText += ", ";
                courseText += courses[i].code;

                // Collect unique student IDs appearing in this slot
                for (int j = 0; j < courses[i].students.size(); j++) {
                    string id = courses[i].students[j];
                    bool alreadyAdded = false;
                    for (int k = 0; k < slotStudents.size(); k++) {
                        if (slotStudents[k] == id) {
                            alreadyAdded = true;
                            break;
                        }
                    }
                    if (!alreadyAdded) {
                        slotStudents.push_back(id);
                    }
                }
            }
        }

        string studentText = "";
        for (int k = 0; k < slotStudents.size(); k++) {
            if (k > 0) studentText += ", ";
            studentText += slotStudents[k];
        }

        // Trim text if it exceeds column width
        if (courseText.size() > 24) courseText = courseText.substr(0, 21) + "...";
        if (studentText.size() > 27) studentText = studentText.substr(0, 24) + "...";

        cout << "| " << left << setw(9) << slotName
             << " | " << left << setw(28) << shiftInfo
             << " | " << left << setw(24) << courseText
             << " | " << left << setw(27) << studentText << " |\n";
    }
    cout << "+-----------+------------------------------+--------------------------+-----------------------------+\n";
}

// Preloaded sample data for quick demo
vector<Course> loadSampleData() {
    vector<Course> courses = {
        {"CSE231", {"101", "102", "103", "104", "105"}},
        {"CSE232", {"102", "110"}},
        {"CSE101", {"108"}},
        {"CSE111", {"101", "102"}},
        {"CSE444", {"101"}},
        {"CSE333", {"101"}}
    };
    return courses;
}

// Take custom course and student input from user
vector<Course> inputCourses() {
    int n;
    cout << "\nHow many courses? (5 to 10): ";
    cin >> n;
    vector<Course> courses(n);
    for (int i = 0; i < n; i++) {
        cout << "\nCourse " << (i + 1) << " Code (e.g. CSE231): ";
        cin >> courses[i].code;
        int m;
        cout << "How many students in " << courses[i].code << "?: ";
        cin >> m;
        courses[i].students.resize(m);
        cout << "Enter " << m << " Student IDs (e.g. 101 102): ";
        for (int j = 0; j < m; j++) {
            cin >> courses[i].students[j];
        }
    }
    return courses;
}

int main() {
    while (true) {
        cout << "\n==========================================================\n";
        cout << "          UNIVERSITY EXAM ROUTINE & CONFLICT SCHEDULER    \n";
        cout << "==========================================================\n";
        cout << "  1. Run Sample Dat#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Course {
    string code;
    vector<string> students;
};

bool hasConflict(Course a, Course b) {
    for (int i = 0; i < a.students.size(); i++) {
        for (int j = 0; j < b.students.size(); j++) {
            if (a.students[i] == b.students[j]) {
                return true;
            }
        }
    }
    return false;
}

vector<vector<int>> buildGraph(vector<Course> courses) {
    int n = courses.size();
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

aset (6 Courses Demo)\n";
        cout << "  2. Enter Courses Manually (5-10 Courses)\n";
        cout << "  3. Exit\n";
        cout << "----------------------------------------------------------\n";
        cout << "  Enter Choice: ";

        int choice;
        cin >> choice;

        if (choice == 1) {
            vector<Course> courses = loadSampleData();
            showRoutine(courses);
        } else if (choice == 2) {
            vector<Course> courses = inputCourses();
            showRoutine(courses);
        } else if (choice == 3) {
            cout << "\nProgram Closed.\n";
            break;
        } else {
            cout << "\nWrong choice! Please enter 1, 2, or 3.\n";
        }
    }
    return 0;
}
