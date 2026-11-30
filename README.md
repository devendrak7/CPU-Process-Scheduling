# CPU Process Scheduling Simulator

A console-based **CPU Process Scheduling Simulator** built in **C++** demonstrating real-world Operating System scheduling concepts using core Data Structures: **Circular Queue** and **Deque (Double-Ended Queue)**.

---

## Features

- **Process Management:** Add processes with Process ID, Burst Time, and Priority Type (`1 = Urgent`, `0 = Normal`) and view all stored processes in tabular form.
- **Round Robin Scheduling (Circular Queue):** Executes processes in fixed Time Quantum slices, re-enqueues unfinished processes at the rear, and generates a Gantt Chart along with Completion Time (CT), Turnaround Time (TAT), Waiting Time (WT), and Averages.
- **Urgent / Normal Priority Scheduling (Deque):** Inserts Urgent processes at the front for immediate execution, Normal processes at the rear, executes from the front, and optionally cancels the lowest-priority process from the rear.
- **Safe Input Handling:** Validates menu inputs and prevents infinite loops on invalid characters or numbers.

---

## Data Structures Used

| Data Structure | Scheduling Mode | Operations Used | Purpose |
| :--- | :--- | :--- | :--- |
| **Circular Queue** | Round Robin Scheduling | `enqueue()`, `dequeue()` | Rotates unfinished processes in fixed time slices |
| **Deque** | Urgent / Normal Scheduling | `insertFront()`, `insertRear()`, `deleteFront()`, `deleteRear()` | Prioritizes urgent tasks at front and supports rear cancellation |

---

## Scheduling Formulas Used

*(Assuming all processes are ready at time `t = 0`)*

- **Completion Time (CT):** Time at which a process finishes execution.
- **Turnaround Time (TAT):** `TAT = CT`
- **Waiting Time (WT):** `WT = TAT - Burst Time`

---

## Project Structure

```text
.
├── main.cpp      # Complete C++ source code
└── README.md     # Project documentation
```

---

## How to Compile & Run

### Using GCC (`g++`)

```bash
g++ main.cpp -o scheduler
./scheduler
```

*(On Windows, run `scheduler.exe`)*

---

## Menu Options

```text
=== CPU PROCESS SCHEDULING SIMULATOR ===
1. Add Process
2. Display Processes
3. Round Robin (Circular Queue)
4. Urgent/Normal (Deque)
5. Exit
```

---

## Sample Output

### Round Robin (Time Quantum = 2)

```text
--- Round Robin (Circular Queue) ---
Gantt Chart: | P1(0-2) | P2(2-4) | P1(4-6) | P2(6-7) |

PID     BT      CT      TAT     WT
P1      4       6       6       2
P2      3       7       7       4

Avg TAT: 6.5
Avg WT : 3
```

### Urgent / Normal Scheduling (Deque)

```text
--- Urgent/Normal Scheduling (Deque) ---
Gantt Chart: | P2(0-3) | P1(3-7) |

PID     Type    BT      CT      TAT     WT
P1      Normal  4       7       7       3
P2      Urgent  3       3       3       0

Avg TAT: 5
Avg WT : 1.5
```

---

## Author

**Devendra Kumawat**
