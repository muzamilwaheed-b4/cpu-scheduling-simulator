#ifndef FCFS_H
#define FCFS_H

#include "Scheduler.h"

class FCFS : public Scheduler {
public:
    void schedule() override {
        sort(processes.begin(), processes.end(),
            [](Process& a, Process& b) {
                return a.arrivalTime < b.arrivalTime;
            });

        int currentTime = 0;
        vector<pair<int,int>> gantt;

        for (auto& p : processes) {
            if (currentTime < p.arrivalTime) {
                currentTime = p.arrivalTime;
            }

            p.waitingTime = currentTime - p.arrivalTime;
            currentTime += p.burstTime;
            p.turnaroundTime = currentTime - p.arrivalTime;

            gantt.push_back({p.pid, currentTime});
        }

        cout << "\n===== FCFS Scheduling =====" << endl;
        displayGantt(gantt);
        displayResults();
    }
};

#endif