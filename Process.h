#ifndef PROCESS_H
#define PROCESS_H

#include <iostream>
#include <string>
using namespace std;

class Process {
public:
    int pid;
    int arrivalTime;
    int burstTime;
    int priority;
    int waitingTime;
    int turnaroundTime;
    int remainingTime;

    Process(int pid, int arrival, int burst, int pri) {
        this->pid = pid;
        this->arrivalTime = arrival;
        this->burstTime = burst;
        this->priority = pri;
        this->waitingTime = 0;
        this->turnaroundTime = 0;
        this->remainingTime = burst;
    }

    void display() {
        cout << "P" << pid
             << "\t" << arrivalTime
             << "\t" << burstTime
             << "\t" << priority
             << "\t" << waitingTime
             << "\t" << turnaroundTime
             << endl;
    }
};

#endif