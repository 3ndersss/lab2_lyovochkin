#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <queue>

using namespace std;

struct Process {
    int id, arrivalTime, burstTime, remainingTime, priority;
    int waitTime = 0, turnTime = 0, finishTime = 0;
};

// Функція для виведення результатів
void printStats(vector<Process> p, string name) {
    float avgWait = 0, avgTurn = 0;
    cout << "\n--- Algorithm: " << name << " ---\n";
    cout << "ID\tArrival\tBurst\tPriority\tFinish\tWait\tTurnaround\n";
    for (auto &i : p) {
        avgWait += i.waitTime;
        avgTurn += i.turnTime;
        cout << i.id << "\t" << i.arrivalTime << "\t" << i.burstTime << "\t" 
             << i.priority << "\t\t" << i.finishTime << "\t" << i.waitTime << "\t" << i.turnTime << endl;
    }
    cout << "Average Waiting Time: " << avgWait / p.size() << endl;
    cout << "Average Turnaround Time: " << avgTurn / p.size() << endl;
}

// 1. FCFS
void runFCFS(vector<Process> p) {
    sort(p.begin(), p.end(), [](Process a, Process b) { return a.arrivalTime < b.arrivalTime; });
    int currentTime = 0;
    for (int i = 0; i < p.size(); i++) {
        if (currentTime < p[i].arrivalTime) currentTime = p[i].arrivalTime;
        p[i].waitTime = currentTime - p[i].arrivalTime;
        currentTime += p[i].burstTime;
        p[i].finishTime = currentTime;
        p[i].turnTime = p[i].finishTime - p[i].arrivalTime;
    }
    printStats(p, "FCFS");
}

// 2. Priority Scheduling
void runPriority(vector<Process> p) {
    sort(p.begin(), p.end(), [](Process a, Process b) {
        if (a.priority == b.priority) return a.arrivalTime < b.arrivalTime;
        return a.priority < b.priority; 
    });
    int currentTime = 0;
    for (int i = 0; i < p.size(); i++) {
        if (currentTime < p[i].arrivalTime) currentTime = p[i].arrivalTime;
        p[i].waitTime = currentTime - p[i].arrivalTime;
        currentTime += p[i].burstTime;
        p[i].finishTime = currentTime;
        p[i].turnTime = p[i].finishTime - p[i].arrivalTime;
    }
    printStats(p, "Priority Scheduling");
}

// 3. Round Robin
void runRR(vector<Process> p, int quantum) {
    int currentTime = 0;
    int completed = 0;
    int n = p.size();
    cout << "\n--- Round Robin Execution Log ---\n";
    
    while (completed < n) {
        bool idle = true;
        for (int i = 0; i < n; i++) {
            if (p[i].arrivalTime <= currentTime && p[i].remainingTime > 0) {
                idle = false;
                int timeToRun = min(p[i].remainingTime, quantum);
                p[i].remainingTime -= timeToRun;
                currentTime += timeToRun;
                cout << "P" << p[i].id << " runs for " << timeToRun << "s (Rem: " << p[i].remainingTime << "s)\n";

                if (p[i].remainingTime == 0) {
                    completed++;
                    p[i].finishTime = currentTime;
                    p[i].turnTime = p[i].finishTime - p[i].arrivalTime;
                    p[i].waitTime = p[i].turnTime - p[i].burstTime;
                }
            }
        }
        if (idle) currentTime++;
    }
    printStats(p, "Round Robin (Quantum=" + to_string(quantum) + ")");
}

int main() {
    int n = 4; // Кількість процесів
    srand(time(0));
    vector<Process> original;

    for (int i = 0; i < n; i++) {
        original.push_back({i + 1, rand() % 5, (rand() % 8) + 2, (rand() % 8) + 2, (rand() % 5) + 1});
    }

    runFCFS(original);
    runPriority(original);
    runRR(original, 2); // Квант часу 2 секунди

    return 0;
}