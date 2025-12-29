#include <iostream>
#include <queue>
#include "Scheduler.h"

class RoundRobinScheduler : public Scheduler {
    int quantum;

public:
    RoundRobinScheduler(int q) {
        quantum = q;
    }

    void schedule(std::vector<Process> processes) override {
        std::queue<int> q;
        int time = 0;
        int n = processes.size();
        std::vector<bool> inQueue(n, false);

        q.push(0);
        inQueue[0] = true;

        std::cout << "\n--- Round Robin Scheduling ---\n";

        while (!q.empty()) {
            int i = q.front();
            q.pop();

            int exec = std::min(quantum, processes[i].remaining);

            std::cout << "P" << processes[i].pid
                      << " [" << time
                      << " -> " << time + exec << "]\n";

            time += exec;
            processes[i].remaining -= exec;

            for (int j = 0; j < n; j++) {
                if (!inQueue[j] && processes[j].arrival <= time &&
                    processes[j].remaining > 0) {
                    q.push(j);
                    inQueue[j] = true;
                }
            }

            if (processes[i].remaining > 0)
                q.push(i);
        }
    }
};
