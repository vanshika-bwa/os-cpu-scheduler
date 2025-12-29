# CPU Scheduling Simulator (C++)

## Overview
This project is a CPU Scheduling Simulator built in C++ to understand
how an Operating System schedules processes on a CPU.

It simulates multiple scheduling algorithms, generates Gantt charts,
and compares performance using waiting time and turnaround time.

## Algorithms Implemented
- First Come First Serve (FCFS)
- Shortest Job First (Non-preemptive)
- Shortest Remaining Time First (Preemptive SJF)
- Priority Scheduling (Non-preemptive)
- Preemptive Priority Scheduling
- Round Robin

## Additional Features
- Dynamic user input
- CPU idle time handling
- Starvation prevention using Aging
- Modular design using OOP (Scheduler interface)

## How Aging Works
To avoid starvation in priority scheduling, aging is implemented by
gradually increasing the priority of waiting processes at fixed time intervals.

## How to Run
```bash
g++ main.cpp -o scheduler
scheduler
