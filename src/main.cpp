#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Course {
    string code;
    vector<string> students;
};

bool hasConflict(Course a, Course b) {
    for (int i = 0; i < a.students.size(); i++) {
        for (int j = 0; j < b.students.size(); j++) {
            if (a.students[i] == b.students[j]) return true;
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

int basicGreedy(int n, vector<vector<int>> graph, vector<int>& slot) {
    slot.assign(n, -1);
    slot[0] = 0;
    int maxSlot = 0;
    for (int i = 1; i < n; i++) {
        vector<bool> used(n, false);
        for (int j = 0; j < graph[i].size(); j++) {
            int nb = graph[i][j];
            if (slot[nb] != -1) used[slot[nb]] = true;
        }
        int color = 0;
        while (used[color]) color++;
        slot[i] = color;
        if (color > maxSlot) maxSlot = color;
    }
    return maxSlot + 1;
}

int welshPowell(int n, vector<vector<int>> graph, vector<int>& slot) {
    slot.assign(n, -1);
    vector<pair<int, int>> deg(n);
    for (int i = 0; i < n; i++) {
        deg[i] = {graph[i].size(), i};
    }
    sort(deg.rbegin(), deg.rend());

    int maxSlot = 0;
    for (int k = 0; k < n; k++) {
        int u = deg[k].second;
        vector<bool> used(n, false);
        for (int j = 0; j < graph[u].size(); j++) {
            int nb = graph[u][j];
            if (slot[nb] != -1) used[slot[nb]] = true;
        }
        int color = 0;
        while (used[color]) color++;
        slot[u] = color;
        if (color > maxSlot) maxSlot = color;
    }
    return maxSlot + 1;
}

string getShiftText(int slotIndex) {
    int day = (slotIndex / 2) + 1;
    if (slotIndex % 2 == 0) return "Day " + to_string(day) + " - Morning (10:00 AM)";
    return "Day " + to_string(day) + " - Afternoon (02:00 PM)";
}

void showRoutine(vector<Course> courses, int algoType) {
    int n = courses.size();
    vector<vector<int>> graph = buildGraph(courses);
    vector<int> slot;
    int totalSlots = 0;
    string algoName = "";

    if (algoType == 1) {
        totalSlots = basicGreedy(n, graph, slot);
        algoName = "Basic Greedy";
    } else {
        totalSlots = welshPowell(n, graph, slot);
        algoName = "Welsh-Powell";
    }

    cout << "\n========================================================================================================\n";
    cout << "  STEP 1: REGISTERED COURSES & CONFLICTS (" << algoName << ")\n";
    cout << "========================================================================================================\n";
    for (int i = 0; i < n; i++) {
        cout << "  " << left << setw(8) << courses[i].code << " -> Students: ";
        string stList = "";
        for (int j = 0; j < courses[i].students.size(); j++) {
            if (j > 0) stList += ", ";
            stList += courses[i].students[j];
        }
        cout << left << setw(28) << stList << " | Clashes with " << graph[i].size() << " course(s)\n";
    }

    cout << "\n+-------------------------------------------------------------------------------------------------------+\n";
    cout << "|  STEP 2: FINAL CLASH-FREE EXAM ROUTINE (" << left << setw(13) << algoName << "| Total Slots: " << left << setw(33) << (to_string(totalSlots) + ")") << "|\n";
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
                for (int j = 0; j < courses[i].students.size(); j++) {
                    string id = courses[i].students[j];
                    bool added = false;
                    for (int k = 0; k < slotStudents.size(); k++) {
                        if (slotStudents[k] == id) { added = true; break; }
                    }
                    if (!added) slotStudents.push_back(id);
                }
            }
        }

        string studentText = "";
        for (int k = 0; k < slotStudents.size(); k++) {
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
}

void compareAlgorithms() {
    int n;
    cout << "\nEnter number of random courses (e.g. 50, 100, 200): ";
    cin >> n;

    srand(time(0));
    vector<vector<int>> graph(n);
    int edges = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (rand() % 4 == 0) {
                graph[i].push_back(j);
                graph[j].push_back(i);
                edges++;
            }
        }
    }

    vector<int> slot1, slot2;
    clock_t t1 = clock();
    int s1 = basicGreedy(n, graph, slot1);
    clock_t t2 = clock();
    double time1 = double(t2 - t1) / CLOCKS_PER_SEC * 1000.0;

    clock_t t3 = clock();
    int s2 = welshPowell(n, graph, slot2);
    clock_t t4 = clock();
    double time2 = double(t4 - t3) / CLOCKS_PER_SEC * 1000.0;

    cout << "\n+-------------------------------------------------------------+\n";
    cout << "|   ALGORITHM COMPARISON (" << n << " Courses, " << edges << " Conflicts)\n";
    cout << "+------------------+-------------------+----------------------+\n";
    cout << "| Algorithm        | Total Slots Used  | Time Taken (ms)      |\n";
    cout << "+------------------+-------------------+----------------------+\n";
    cout << "| " << left << setw(16) << "Basic Greedy" << " | " << left << setw(17) << s1 << " | " << left << setw(20) << time1 << " |\n";
    cout << "| " << left << setw(16) << "Welsh-Powell" << " | " << left << setw(17) << s2 << " | " << left << setw(20) << time2 << " |\n";
    cout << "+------------------+-------------------+----------------------+\n";
}

vector<Course> loadSampleData() {
    return {
        {"CSE231", {"101", "102", "103", "104", "105"}},
        {"CSE232", {"102", "110"}},
        {"CSE101", {"108"}},
        {"CSE111", {"101", "102"}},
        {"CSE444", {"101"}},
        {"CSE333", {"101"}}
    };
}

vector<Course> inputCourses() {
    int n;
    cout << "\nHow many courses? (5 to 10): ";
    cin >> n;
    vector<Course> courses(n);
    for (int i = 0; i < n; i++) {
        cout << "\nCourse " << (i + 1) << " Code: ";
        cin >> courses[i].code;
        int m;
        cout << "How many students in " << courses[i].code << "?: ";
        cin >> m;
        courses[i].students.resize(m);
        cout << "Enter " << m << " Student IDs: ";
        for (int j = 0; j < m; j++) cin >> courses[i].students[j];
    }
    return courses;
}

int main() {
    while (true) {
        cout << "\n==========================================================\n";
        cout << "       UNIVERSITY EXAM ROUTINE & CONFLICT SCHEDULER       \n";
        cout << "==========================================================\n";
        cout << "  1. Run Sample Dataset (Basic Greedy + Rooms)\n";
        cout << "  2. Run Sample Dataset (Welsh-Powell + Rooms)\n";
        cout << "  3. Enter Courses Manually (Welsh-Powell)\n";
        cout << "  4. Compare Algorithms on Large Dataset (50-500 Courses)\n";
        cout << "  5. Exit\n";
        cout << "----------------------------------------------------------\n";
        cout << "  Enter Choice: ";

        int choice;
        cin >> choice;
        if (choice == 1) showRoutine(loadSampleData(), 1);
        else if (choice == 2) showRoutine(loadSampleData(), 2);
        else if (choice == 3) showRoutine(inputCourses(), 2);
        else if (choice == 4) compareAlgorithms();
        else if (choice == 5) {
            cout << "\nProgram Closed.\n";
            break;
        } else {
            cout << "\nWrong choice! Please enter 1 to 5.\n";
        }
    }
    return 0;
}
