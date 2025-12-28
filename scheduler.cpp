#include <iostream>
#include <vector>
using namespace std;

struct Process {
    int pid, arrival, burst, remaining;
    int priority;
    int waitCounter;
    int startTime;
    int finishTime;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    cout << "\nEnter Arrival Time, Burst Time, Priority for each process\n";
    cout << "(Smaller priority number = higher priority)\n\n";

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;

        cout << "P" << p[i].pid << " Arrival Time: ";
        cin >> p[i].arrival;

        cout << "P" << p[i].pid << " Burst Time: ";
        cin >> p[i].burst;

        cout << "P" << p[i].pid << " Priority: ";
        cin >> p[i].priority;

        p[i].remaining = p[i].burst;
        p[i].waitCounter = 0;
        p[i].startTime = -1;
        p[i].finishTime = -1;

        cout << endl;
    }

    int THRESHOLD;
    cout << "Enter waiting threshold for boost (e.g., 3 or 5): ";
    cin >> THRESHOLD;

    int time = 0, completed = 0;
    vector<int> gantt;

    while (completed < n) {
        // Select best process (highest priority = smallest number)
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0) {
                if (best == -1) best = i;
                else {
                    if (p[i].priority < p[best].priority) best = i;
                    else if (p[i].priority == p[best].priority) {
                        if (p[i].pid < p[best].pid) best = i; // tie-breaker
                    }
                }
            }
        }

        // If nothing ready -> CPU idle
        if (best == -1) {
            gantt.push_back(-1);
            time++;
            continue;
        }

        // First response time
        if (p[best].startTime == -1) p[best].startTime = time;

        // Run for 1 unit (PREEMPTIVE)
        gantt.push_back(p[best].pid);
        p[best].remaining--;
        time++;

        // Update waiting + BOOST others
        for (int i = 0; i < n; i++) {
            if (i == best) continue;

            if (p[i].arrival <= time && p[i].remaining > 0) {
                p[i].waitCounter++;

                if (p[i].waitCounter >= THRESHOLD) {
                    int oldP = p[i].priority;
                    p[i].priority -= 1;          // BOOST (aging)
                    if (p[i].priority < 0) p[i].priority = 0;
                    p[i].waitCounter = 0;

                    // Boost Print
                    cout << "Time " << time << ": BOOST P" << p[i].pid
                         << " priority " << oldP << " -> " << p[i].priority
                         << " (wait reset)\n";
                }
            }
        }

        // If finished
        if (p[best].remaining == 0) {
            p[best].finishTime = time;
            completed++;
        }
    }

    // WT/TAT/RT
    double totalWT = 0, totalTAT = 0, totalRT = 0;

    cout << "\n\nPID\tAT\tBT\tCT\tTAT\tWT\tRT\n";
    for (int i = 0; i < n; i++) {
        int CT = p[i].finishTime;
        int TAT = CT - p[i].arrival;
        int WT  = TAT - p[i].burst;
        int RT  = p[i].startTime - p[i].arrival;

        totalWT += WT;
        totalTAT += TAT;
        totalRT += RT;

        cout << "P" << p[i].pid << "\t" << p[i].arrival << "\t" << p[i].burst
             << "\t" << CT << "\t" << TAT << "\t" << WT << "\t" << RT << "\n";
    }

    cout << "\nAverage WT  = " << (totalWT / n);
    cout << "\nAverage TAT = " << (totalTAT / n);
    cout << "\nAverage RT  = " << (totalRT / n) << "\n";

    // Gantt Chart (compressed)
    cout << "\nGantt Chart:\n";
    int s = 0;
    while (s < (int)gantt.size()) {
        int pid = gantt[s];
        int e = s;
        while (e < (int)gantt.size() && gantt[e] == pid) e++;

        cout << "[" << s << "-" << e << "] ";
        if (pid == -1) cout << "IDLE";
        else cout << "P" << pid;
        cout << "  ";

        s = e;
    }
    cout << "\n";

    return 0;
}
