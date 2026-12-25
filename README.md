# University Exam & Routine Conflict Scheduler

**Course:** CSE 232 — Algorithms (Track B: Applied Problem Solving)  
**Student:** Shaimon Taswor Chowdhury (BUBT, CSE Intake 56, Section 6,id:219)
             Masnun Hasan (BUBT, CSE Intake 56, Section 6,id:210)

## Current Progress
* Modeled exam scheduling as a **Graph Coloring** problem (Course = Node, Common Student = Edge, Exam Shift = Color).
* Implemented conflict graph builder using Adjacency List in `src/main.cpp`.
* Implemented both **Basic Greedy Coloring** and **Welsh-Powell Algorithm** (degree-based sorting for slot optimization).
* Added **Course-wise Room Allocation** (`Room 301` to `Room 305`) and a **5-column schedule table** showing Slots, Days/Shifts, Courses, Assigned Rooms, and Appearing Students.
* Added **Large Dataset Algorithm Comparison** (50–500+ random courses) to compare total slots used and execution time (`clock()`).

## How to Build & Run
### Option 1: Using Terminal / Command Prompt
Make sure you have a C++ compiler (`g++`) installed, then run the following commands from the root directory of the repository:

```bash
g++ -static src/main.cpp -o scheduler
./scheduler


## How to Test
Run the program and choose any option from the interactive menu:

* **Option `1` (Basic Greedy + Rooms):** Runs the built-in 6-course sample dataset using the Basic Greedy Coloring algorithm and displays the conflict list along with the 5-column exam routine table.
* **Option `2` (Welsh-Powell + Rooms):** Runs the same 6-course sample dataset using the Welsh-Powell algorithm (sorts courses by highest conflict degree first) and displays the optimized schedule with room assignments.
* **Option `3` (Manual Input - Welsh-Powell):** Allows you to enter custom courses and student IDs manually (e.g., 5–10+ courses) for live testing and generates a clash-free routine.
* **Option `4` (Large Dataset Comparison):** Generates a random conflict graph for a large number of courses (e.g., `50`, `100`, `200`, `500`) and compares **Basic Greedy vs Welsh-Powell** based on total slots used and execution time (ms).
* **Option `5` (Exit):** Closes the program.
