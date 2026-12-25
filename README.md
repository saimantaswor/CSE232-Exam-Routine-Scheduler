# University Exam Routine & Conflict Scheduler (CSE 232)

A C++ console application (Track B: Applied Problem Solving) that models university exam scheduling as **Graph Coloring** and compares three algorithms.

## Algorithms & Complexity
| Algorithm | Time Complexity | Extra Space | Description |
| :--- | :--- | :--- | :--- |
| Basic Greedy | O(V + E) | O(V) | Colors courses in input order |
| Welsh-Powell | O(V log V + E) | O(V) | Colors highest-degree courses first |
| Exact Backtracking | O(V^V) worst-case | O(V) | Finds exact minimum slots for small n (<= 12) |

*(V = number of courses, E = number of conflict pairs)*

## Project Structure
* `src/` — C++ source and header files (`main.cpp`, `Graph`, `Scheduler`, `Benchmark`, `UI`, `PlotResults`)
* `data/` — `sample_courses.txt` input dataset
* `results/` — generated experiment CSVs and plots
* `proposal.pdf` — project proposal
* `report.pdf` — final project report
* `slides.pdf` — presentation slides

## Build & Run
Run from the **project root folder**:
```bash
g++ -std=c++11 src/main.cpp src/Graph.cpp src/Scheduler.cpp src/Benchmark.cpp src/UI.cpp -o scheduler
./scheduler
