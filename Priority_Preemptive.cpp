#include <iostream>
#include <vector>
#include <climits>
#include "Scheduler.h"

class PreemptivePriorityScheduler : public Scheduler {
public:
    void schedule(std::vector<Process> processes) override {
        int n = processes.size();
        int completed = 0;
        int time = 0;
        int prev = -1;

        const int AGING_INTERVAL = 5; // every 5 time units
        std::cout << "\n--- Preemptive Priority Scheduling (with Aging) ---\n";
        std::cout << "Gantt Chart:\n";

        while (completed < n) {
            int idx = -1;
            int bestPriority = INT_MAX;

            // select highest priority (lowest value)
            for (int i = 0; i < n; i++) {
                if (processes[i].arrival <= time &&
                    processes[i].remaining > 0 &&
                    processes[i].priority < bestPriority) {
                    bestPriority = processes[i].priority;
                    idx = i;
                }
            }

            // CPU idle
            if (idx == -1) {
                time++;
                continue;
            }

            // context switch info
            if (prev != idx) {
                std::cout << "Time " << time
                          << " -> P" << processes[idx].pid << "\n";
                prev = idx;
            }

            // execute for 1 unit
            processes[idx].remaining--;
            time++;

            // ---- AGING ----
            if (time % AGING_INTERVAL == 0) {
                for (int i = 0; i < n; i++) {
                    if (i != idx &&
                        processes[i].remaining > 0 &&
                        processes[i].arrival <= time &&
                        processes[i].priority > 0) {
                        processes[i].priority--; // increase priority
                    }
                }
            }

            // process completed
            if (processes[idx].remaining == 0) {
                completed++;
                processes[idx].completion = time;
                processes[idx].turnaround =
                    processes[idx].completion - processes[idx].arrival;
                processes[idx].waiting =
                    processes[idx].turnaround - processes[idx].burst;
            }
        }

        printAverages(processes);
    }

private:
    void printAverages(std::vector<Process>& processes) {
        float avgWT = 0, avgTAT = 0;
        for (auto &p : processes) {
            avgWT += p.waiting;
            avgTAT += p.turnaround;
        }
        std::cout << "Average WT: " << avgWT / processes.size() << "\n";
        std::cout << "Average TAT: " << avgTAT / processes.size() << "\n";
    }
};
