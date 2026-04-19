#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <iostream>
#include <vector>
#include <algorithm>
#include "Process.h"
using namespace std;

class Scheduler {
protected:
    vector<Process> processes;

public:
    void addProcess(Process p) {
        processes.push_back(p);
    }

    virtual void schedule() = 0;

    void displayResults() {
        cout << "\nPID\tArrival\tBurst\tPriority\tWaiting\tTurnaround" << endl;
        cout << "------------------------------------------------------------" << endl;
        for (auto& p : processes) {
            p.display();
        }

        float avgWaiting = 0, avgTurnaround = 0;
        for (auto& p : processes) {
            avgWaiting += p.waitingTime;
            avgTurnaround += p.turnaroundTime;
        }
        avgWaiting /= processes.size();
        avgTurnaround /= processes.size();

        cout << "\nAverage Waiting Time:    " << avgWaiting << endl;
        cout << "Average Turnaround Time: " << avgTurnaround << endl;
    }

    void displayGantt(vector<pair<int,int>>& gantt) {
        cout << "\nGantt Chart:" << endl;
        cout << " ";
        for (auto& g : gantt) {
            cout << "----";
        }
        cout << endl << "|";
        for (auto& g : gantt) {
            cout << " P" << g.first << "|";
        }
        cout << endl << " ";
        for (auto& g : gantt) {
            cout << "----";
        }
        cout << endl;
        cout << "0";
        for (auto& g : gantt) {
            cout << "   " << g.second;
        }
        cout << endl;
    }
};

#endif