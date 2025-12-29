#ifndef PROCESS_H
#define PROCESS_H

struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int priority;
    int waiting;
    int turnaround;
    int completion;

    Process(int id, int at, int bt, int pr = 0) {
        pid = id;
        arrival = at;
        burst = bt;
        remaining = bt;
        priority = pr;
        waiting = 0;
        turnaround = 0;
        completion = 0;
    }
};

#endif
