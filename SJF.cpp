#include <iostream>
#include "Scheduler.h"

class SJFScheduler : public Scheduler {
public:
    void schedule(std::vector<Process> processes) override {
        int n = processes.size();
        std::vector<bool> done(n, false);
        int time = 0, completed = 0;

        std::cout << "\n--- SJF Scheduling ---\n";

        while (completed < n) {
            int idx = -1, minBurst = 1e9;

            for (int i = 0; i < n; i++) {
                if (!done[i] && processes[i].arrival <= time &&
                    processes[i].burst < minBurst) {
                    minBurst = processes[i].burst;
                    idx = i;
                }
            }

            if (idx == -1) {
                time++;
                continue;
            }

            std::cout << "P" << processes[idx].pid
                      << " [" << time
                      << " -> " << time + processes[idx].burst << "]\n";

            time += processes[idx].burst;
            done[idx] = true;
            completed++;
        }
    }
};
