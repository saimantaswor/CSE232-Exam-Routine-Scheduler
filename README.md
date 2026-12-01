# University Exam & Routine Conflict Scheduler

**Course:** CSE 232 — Algorithms (Track B: Applied Problem Solving)  
**Student:** Masnun Hasan (BUBT, CSE Intake 56, Section 6)
             Shaimon Taswor Chowdhury (BUBT, CSE Intake 56, Section 6)

## Current Progress
* Modeled exam scheduling as a Graph Coloring problem (Course = Node, Common Student = Edge, Exam Shift = Color).
* Implemented conflict graph builder and **Basic Greedy Coloring** ($O(V^2)$ time complexity) from scratch in `src/main.cpp`.
* Added a 4-column schedule output table mapping slots to Exam Days and Morning/Afternoon shifts.

## How to Build & Run
From the root directory of the repository, compile and run:
```bash
g++ -static src/main.cpp -o scheduler
./scheduler
```
*(On Windows Command Prompt, run `scheduler.exe`)*

## How to Test
* **Option `1`:** Runs the ready-made 6-course dataset and shows the clash-free exam routine.
* **Option `2`:** Lets you enter 5–10 courses and student IDs manually for live testing.
