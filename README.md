# University Exam & Routine Conflict Scheduler

**Course:** CSE 232 — Algorithms (Track B)  
**Author:** Masnun Hasan (BUBT, CSE Intake 56)

## Overview
A simple C++ application that generates conflict-free university exam routines using **Basic Greedy Graph Coloring**.
* **Node:** Course
* **Edge:** Common student between two courses (conflict)
* **Color:** Exam Time Slot (mapped to Day & Morning/Afternoon shift)

## Complexity
* **Time Complexity:** $O(V^2)$
* **Space Complexity:** $O(V + E)$

## How to Build & Run
```bash
g++ -static src/main.cpp -o scheduler
./scheduler
```
*(On Windows, run `scheduler.exe`)*

## Features
1. **Sample Demo:** Schedules 6 built-in courses and displays a 4-column clash-free routine table.
2. **Manual Input:** Lets you enter 5–10 custom courses and student IDs to generate a timetable.
