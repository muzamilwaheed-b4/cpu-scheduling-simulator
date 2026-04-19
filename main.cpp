#include <iostream>
#include "FCFS.h"
#include "Priority.h"
#include "RoundRobin.h"
using namespace std;

void getProcesses(Scheduler& scheduler) {
    int n;
    cout << "How many processes? ";
    cin >> n;

    for (int i = 1; i <= n; i++) {
        int arrival, burst, priority;
        cout << "\nProcess " << i << ":" << endl;
        cout << "Arrival Time: ";
        cin >> arrival;
        cout << "Burst Time: ";
        cin >> burst;
        cout << "Priority (1 = highest): ";
        cin >> priority;

        Process p(i, arrival, burst, priority);
        scheduler.addProcess(p);
    }
}

int main() {
    int choice;

    cout << "================================" << endl;
    cout << "   CPU Scheduling Simulator     " << endl;
    cout << "================================" << endl;
    cout << "1. FCFS" << endl;
    cout << "2. Priority Scheduling" << endl;
    cout << "3. Round Robin" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
        FCFS fcfs;
        getProcesses(fcfs);
        fcfs.schedule();
    }
    else if (choice == 2) {
        Priority priority;
        getProcesses(priority);
        priority.schedule();
    }
    else if (choice == 3) {
        int quantum;
        cout << "Time Quantum: ";
        cin >> quantum;
        RoundRobin rr(quantum);
        getProcesses(rr);
        rr.schedule();
    }
    else {
        cout << "Invalid choice!" << endl;
    }

    return 0;
}