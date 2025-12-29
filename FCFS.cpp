#include <iostream>
#include <algorithm>
#include "Scheduler.h"

class FCFSScheduler : public Scheduler {
public:
    void schedule(std::vector<Process> processes) override {
        std::sort(processes.begin(), processes.end(),
                  [](Process a, Process b) {
                      return a.arrival < b.arrival;
                  });

        int time = 0;
        float avgWT = 0, avgTAT = 0;

        std::cout << "\n--- FCFS Scheduling ---\n";

        for (auto &p : processes) {
            if (time < p.arrival)
                time = p.arrival;

            p.waiting = time - p.arrival;
            p.turnaround = p.waiting + p.burst;

            std::cout << "P" << p.pid
                      << " [" << time
                      << " -> " << time + p.burst << "]\n";

            time += p.burst;
            avgWT += p.waiting;
            avgTAT += p.turnaround;
        }

        std::cout << "Average WT: " << avgWT / processes.size() << "\n";
        std::cout << "Average TAT: " << avgTAT / processes.size() << "\n";
    }
};
