#ifndef ROUNDROBIN_H
#define ROUNDROBIN_H

#include "Scheduler.h"
#include <queue>

class RoundRobin : public Scheduler {
private:
    int quantum;

public:
    RoundRobin(int q) {
        quantum = q;
    }

    void schedule() override {
        sort(processes.begin(), processes.end(),
            [](Process& a, Process& b) {
                return a.arrivalTime < b.arrivalTime;
            });

        queue<int> readyQueue;
        vector<pair<int,int>> gantt;
        int currentTime = 0;
        int completed = 0;
        int n = processes.size();
        vector<bool> inQueue(n, false);

        readyQueue.push(0);
        inQueue[0] = true;

        while (completed != n) {
            int i = readyQueue.front();
            readyQueue.pop();

            int timeSlice = min(quantum, processes[i].remainingTime);
            processes[i].remainingTime -= timeSlice;
            currentTime += timeSlice;

            gantt.push_back({processes[i].pid, currentTime});

            for (int j = 0; j < n; j++) {
                if (!inQueue[j] && j != i &&
                    processes[j].arrivalTime <= currentTime &&
                    processes[j].remainingTime > 0) {
                    readyQueue.push(j);
                    inQueue[j] = true;
                }
            }

            if (processes[i].remainingTime > 0) {
                readyQueue.push(i);
            } else {
                processes[i].turnaroundTime = currentTime - processes[i].arrivalTime;
                processes[i].waitingTime = processes[i].turnaroundTime - processes[i].burstTime;
                completed++;
            }
        }

        cout << "\n===== Round Robin Scheduling (Quantum = " << quantum << ") =====" << endl;
        displayGantt(gantt);
        displayResults();
    }
};

#endif