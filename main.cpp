#include <iostream>
#include <vector>
#include "Process.h"

#include "FCFS.cpp"
#include "SJF.cpp"
#include "SJF_Preemptive.cpp"
#include "Priority.cpp"
#include "Priority_Preemptive.cpp"
#include "RoundRobin.cpp"

using namespace std;

int main() {

    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes;
    int at, bt, pr;

    for (int i = 0; i < n; i++) {
        cout << "\nProcess " << i + 1 << " Arrival Time: ";
        cin >> at;
        cout << "Process " << i + 1 << " Burst Time: ";
        cin >> bt;
        cout << "Process " << i + 1 << " Priority: ";
        cin >> pr;

        processes.push_back(Process(i + 1, at, bt, pr));
    }

    int quantum;
    cout << "\nEnter Time Quantum for Round Robin: ";
    cin >> quantum;

    FCFSScheduler fcfs;
    SJFScheduler sjf;
    SJFPreemptiveScheduler sjfPre;
    PriorityScheduler priority;
    PreemptivePriorityScheduler prePr;
    RoundRobinScheduler rr(quantum);

    fcfs.schedule(processes);
    sjf.schedule(processes);
    sjfPre.schedule(processes);
    priority.schedule(processes);
    prePr.schedule(processes);
    rr.schedule(processes);

    return 0;
}
