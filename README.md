# University Exam Routine & Conflict Scheduler (CSE 232)
# Team Ma-Sha
ID:20254103210 And
ID:20254103219

A pure C++ console application (CSE 232 Fall 2026 — Track B: Applied Problem Solving) that models university exam scheduling as **Graph Coloring** and evaluates three algorithms with zero external dependencies.

## Features
- Detects student conflicts between courses automatically using an adjacency-list conflict graph.
- Generates clash-free day-wise **Morning (10:00 AM)** and **Afternoon (02:00 PM)** exam shifts with room assignments.
- Includes self-verification (`isValidColoring`) to guarantee zero student clashes in every schedule.
- Supports loading courses from `data/sample_courses.txt` as well as manual console input.
- Runs a reproducible benchmark suite across 3 graph families, saves summary CSV files, and generates labeled SVG plots directly in C++.

## Algorithms & Complexity
| Algorithm | Time Complexity | Extra Space | Description |
| :--- | :--- | :--- | :--- |
| Basic Greedy | O(V + E) | O(V) | Assigns the lowest free slot in input order |
| Welsh-Powell | O(V log V + E) | O(V) | Sorts courses by descending degree before greedy coloring |
| Exact Backtracking | O(V^V) worst-case | O(V) | Finds the exact minimum slots (chromatic number) for small n (<= 12) |

*(V = number of courses, E = number of conflicting course pairs)*

## Project Structure
```text
├── src/
│   ├── Course.h                 # Course struct definition
│   ├── Graph.h / .cpp           # Conflict detection, graph builder, validity checker
│   ├── Scheduler.h / .cpp       # Basic Greedy, Welsh Powell, Exact Backtracking
│   ├── Benchmark.h / .cpp       # Reproducible experiment runner & CSV export
│   ├── PlotResults.h / .cpp     # Pure C++ SVG plot generator
│   ├── UI.h / .cpp              # Routine display, file loader, manual input
│   └── main.cpp                 # Interactive menu
├── data/
│   └── sample_courses.txt       # Sample input dataset
├── results/                     # Generated CSV tables and SVG plots
├── algo_project_proposal (1).pdf # Project proposal
├── final_report.pdf             # Final project report
├── slides.pdf                   # Presentation slides
└── README.md
## Build & Run
Run these commands from the **project root folder** (so the relative paths `data/` and `results/` resolve properly):

```bash
g++ -std=c++11 src/main.cpp src/Graph.cpp src/Scheduler.cpp src/Benchmark.cpp src/PlotResults.cpp src/UI.cpp -o scheduler
./scheduler
```
*(On Windows Command Prompt or PowerShell, run `scheduler.exe` instead of `./scheduler`. If using Code::Blocks, add all `.cpp` and `.h` files inside `src/` to one project, enable `-std=c++11`, and set the execution working directory to the project root folder.)*

## Menu Options
1. **Run Sample Dataset (Basic Greedy + Rooms)**
2. **Run Sample Dataset (Welsh-Powell + Rooms)**
3. **Run Sample Dataset (Exact Backtracking + Rooms)**
4. **Enter Courses Manually (Welsh-Powell)**
5. **Run Full Experiment Suite (3 Families, Save CSV)**
6. **Generate SVG Plots from Results CSV**
7. **Exit**

## Input Data Format (`data/sample_courses.txt`)
```text
<total_courses>
<course_code> <student_count> <student_id_1> <student_id_2> ...
```
Example:
```text
6
CSE231 5 101 102 103 104 105
CSE232 2 102 110
```

## Reproducing Experiments & Plots
No Python or external plotting libraries are required.

1. Run the compiled program and choose **Option 5** (`Run Full Experiment Suite`):
   - **Scalability Experiment:** Tests `BasicGreedy` vs `WelshPowell` on 3 input families (`Random` p=0.25, `Structured` 4-group departmental p=0.60/0.05, and `WorstCase` complete graph K_n) with geometric sizes `n = 25, 50, 100, 200, 400`, repeated `5` times each using fixed deterministic `mt19937` seeds. Reports mean, standard deviation, min, max, and theoretical operation counts.
   - **Optimality Validation:** Compares `BasicGreedy` and `WelshPowell` against `Exact Backtracking` on small graphs (`n = 4, 6, 8, 10`, 5 repeats each) and verifies clash-free validity.
   - Saves `results/scalability_results.csv` and `results/validation_results.csv`.
2. Next, choose **Option 6** (`Generate SVG Plots from Results CSV`):
   - Saves three labeled multi-panel vector plots inside `results/`:
     - `runtime_vs_size.svg` (runtime with std dev error bars + scaled `O(V log V + E)` curve)
     - `slots_vs_size.svg` (exam slots used vs input size with std dev error bars)
     - `optimality_validation.svg` (greedy & Welsh-Powell vs exact backtracking on small n)
   - Double-click any `.svg` file to view it in a web browser, or inspect it directly on GitHub.
