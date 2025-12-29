#include <iostream>
#include <vector>
#include <climits>
#include "Scheduler.h"

class SJFPreemptiveScheduler : public Scheduler {
public:
    void schedule(std::vector<Process> processes) override {
        int n = processes.size();
        int completed = 0, time = 0;
        int prev = -1;

        std::cout << "\n--- Preemptive SJF (SRTF) ---\n";
        std::cout << "Gantt Chart:\n";

        while (completed < n) {
            int idx = -1;
            int minRemaining = INT_MAX;

            for (int i = 0; i < n; i++) {
                if (processes[i].arrival <= time &&
                    processes[i].remaining > 0 &&
                    processes[i].remaining < minRemaining) {
                    minRemaining = processes[i].remaining;
                    idx = i;
                }
            }

            if (idx == -1) {
                time++;
                continue;
            }

            if (prev != idx) {
                std::cout << "Time " << time
                          << " -> P" << processes[idx].pid << "\n";
                prev = idx;
            }

            processes[idx].remaining--;
            time++;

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
