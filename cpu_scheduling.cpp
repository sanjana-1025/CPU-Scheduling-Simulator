#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

class Process {
public:
    int id, arrival, burst, priority;
    int waiting = 0, turnaround = 0;
};

class Scheduler {
public:
    // FCFS
    void fcfs(vector<Process> p) {
        sort(p.begin(), p.end(), [](Process a, Process b) {
            return a.arrival < b.arrival;
        });

        int time = 0;
        float totalWT = 0, totalTAT = 0;

        for (auto &proc : p) {
            if (time < proc.arrival)
                time = proc.arrival;

            proc.waiting = time - proc.arrival;
            time += proc.burst;
            proc.turnaround = proc.waiting + proc.burst;

            totalWT += proc.waiting;
            totalTAT += proc.turnaround;
        }

        display(p, totalWT, totalTAT);
    }

    // SJF (Non-Preemptive)
    void sjf(vector<Process> p) {
        sort(p.begin(), p.end(), [](Process a, Process b) {
            return a.burst < b.burst;
        });

        int time = 0;
        float totalWT = 0, totalTAT = 0;

        for (auto &proc : p) {
            proc.waiting = time;
            time += proc.burst;
            proc.turnaround = proc.waiting + proc.burst;

            totalWT += proc.waiting;
            totalTAT += proc.turnaround;
        }

        display(p, totalWT, totalTAT);
    }

    // Priority Scheduling
    void priorityScheduling(vector<Process> p) {
        sort(p.begin(), p.end(), [](Process a, Process b) {
            return a.priority < b.priority;
        });

        int time = 0;
        float totalWT = 0, totalTAT = 0;

        for (auto &proc : p) {
            proc.waiting = time;
            time += proc.burst;
            proc.turnaround = proc.waiting + proc.burst;

            totalWT += proc.waiting;
            totalTAT += proc.turnaround;
        }

        display(p, totalWT, totalTAT);
    }

    // Round Robin
    void roundRobin(vector<Process> p, int quantum) {
        queue<int> q;
        vector<int> remaining;

        int n = p.size();
        for (int i = 0; i < n; i++) {
            remaining.push_back(p[i].burst);
            q.push(i);
        }

        int time = 0;
        float totalWT = 0, totalTAT = 0;

        while (!q.empty()) {
            int i = q.front();
            q.pop();

            if (remaining[i] > quantum) {
                time += quantum;
                remaining[i] -= quantum;
                q.push(i);
            } else {
                time += remaining[i];
                p[i].waiting = time - p[i].burst;
                p[i].turnaround = time;
                remaining[i] = 0;
            }
        }

        for (auto &proc : p) {
            totalWT += proc.waiting;
            totalTAT += proc.turnaround;
        }

        display(p, totalWT, totalTAT);
    }

    void display(vector<Process> &p, float totalWT, float totalTAT) {
        cout << "\nID\tWT\tTAT\n";
        for (auto &proc : p)
            cout << proc.id << "\t" << proc.waiting << "\t" << proc.turnaround << endl;

        cout << "\nAverage Waiting Time: " << totalWT / p.size();
        cout << "\nAverage Turnaround Time: " << totalTAT / p.size() << endl;
    }
};

int main() {
    int n, choice, quantum;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes(n);

    for (int i = 0; i < n; i++) {
        processes[i].id = i + 1;
        cout << "Process " << i + 1 << " Arrival Time: ";
        cin >> processes[i].arrival;
        cout << "Burst Time: ";
        cin >> processes[i].burst;
        cout << "Priority: ";
        cin >> processes[i].priority;
    }

    Scheduler scheduler;

    cout << "\n1.FCFS\n2.SJF\n3.Priority\n4.Round Robin\nChoose: ";
    cin >> choice;

    switch (choice) {
        case 1: scheduler.fcfs(processes); break;
        case 2: scheduler.sjf(processes); break;
        case 3: scheduler.priorityScheduling(processes); break;
        case 4:
            cout << "Enter Quantum: ";
            cin >> quantum;
            scheduler.roundRobin(processes, quantum);
            break;
        default: cout << "Invalid choice!";
    }

    return 0;
}