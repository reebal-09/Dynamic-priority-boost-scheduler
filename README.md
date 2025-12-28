# Dynamic Priority Boost CPU Scheduler (Preemptive + Aging)

This project simulates a **preemptive priority CPU scheduler** that applies **dynamic priority boosting (aging)** to reduce starvation.  
> Lower priority number = higher priority.

## What this demonstrates (OS Concepts)
- CPU Scheduling (ready queue selection)
- **Preemptive priority scheduling**
- Starvation & fairness
- **Aging / Dynamic Priority Boost** using a waiting threshold
- Scheduling metrics: CT, TAT, WT, RT
- Gantt chart style timeline

## How it works (high level)
At each time unit:
1. Pick the ready process with the **best priority** (smallest number)
2. Run it for **1 time unit** (preemptive)
3. Increase waiting counters for other ready processes
4. If a process waits for `THRESHOLD` units, boost its priority (`priority--`) and reset its waiting counter

## Build & Run
### Windows (MinGW / g++)
```bash
g++ scheduler.cpp -o scheduler
scheduler.exe
```

### Linux / macOS
```bash
g++ scheduler.cpp -o scheduler
./scheduler
```

## Input format
- Number of processes `n`
- For each process:
  - Arrival Time (AT)
  - Burst Time (BT)
  - Priority (smaller is higher)
- Waiting threshold for boost `THRESHOLD` (e.g., 2, 3, 5)

## Sample test case (shows preemption + boosting)
```
n = 3
P1: AT=0, BT=10, Priority=3
P2: AT=2, BT=3,  Priority=0
P3: AT=1, BT=5,  Priority=6
THRESHOLD = 2
```

Expected behavior:
- P1 starts first
- P2 arrives with higher priority and **preempts** P1
- P3 waits and receives **boost** events (printed in output)

## Output
The program prints:
- Boost events, e.g. `Time 10: BOOST P3 priority 2 -> 1`
- Table: PID, AT, BT, CT, TAT, WT, RT
- Average WT, TAT, RT
- Compressed Gantt chart

## Repository structure (suggested)
```
Dynamic-Priority-Boost-Scheduler/
├─ src/
│  └─ scheduler.cpp
├─ docs/
│  ├─ Documentation.docx
│  └─ Demo_Video_Script.md
├─ slides/
│  └─ Presentation.pptx
├─ screenshots/
└─ README.md
```

## Team (fill in)
- Member 1: __________________ (Role: ____________)
- Member 2: __________________ (Role: ____________)
- Member 3: __________________ (Role: ____________)
- Member 4: __________________ (Role: ____________)
- Member 5: __________________ (Role: ____________)

## License
For academic / educational use.
