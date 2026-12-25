# CPU Scheduling Visualizer

A graphical CPU scheduling simulator written in C using raylib, designed to visualize process execution, preemption, and scheduling performance through interactive Gantt charts.

The project implements four CPU scheduling algorithms and allows users to experiment with different process arrival times and burst times to understand how scheduling policies affect CPU allocation and process waiting times.

## Features

- Interactive graphical interface using raylib
- Support for up to 10 processes
- User-defined arrival and burst times
- Dynamic Gantt chart generation
- Visualization of CPU idle periods and preemption
- Per-process scheduling statistics
- Average waiting and turnaround times
- Modular architecture with independent scheduling implementations

## Implemented Algorithms

| Algorithm | Abbreviation | Type | Selection Criteria |
|-----------|-------------|------|--------------------|
| First Come First Served | FCFS | Non-preemptive | Earliest arrival time |
| Shortest Job First | SJF | Non-preemptive | Shortest available CPU burst |
| Shortest Time-to-Completion First | STCF | Preemptive | Shortest remaining execution time |
| Round Robin | RR | Preemptive | FIFO ready queue with a fixed time quantum |

Round Robin currently uses a time quantum of **2 time units**.

## Tech Stack

- **Language:** C
- **Graphics Library:** raylib
- **Compiler:** GCC
- **Build System:** GNU Make
- **Target Platform:** Linux

## Project Structure

```text
scheduling/
├── main.c          # Entry point and algorithm selection
├── sched.h         # Shared structures and function declarations
├── sched_ui.c      # Graphical interface and Gantt chart rendering
├── fcfs.c          # First Come First Served
├── sjf.c           # Shortest Job First
├── stcf.c          # Shortest Time-to-Completion First
├── rr.c            # Round Robin
├── Makefile        # Build configuration
└── README.md
```
## Demo
[Youtube Link](https://www.youtube.com/watch?v=cyhSuIaLPPg)

## Installation

### 1. Install dependencies

For Ubuntu/Debian:

```bash
sudo apt update
sudo apt install git build-essential libgl1-mesa-dev libx11-dev fonts-dejavu-core
```

Install raylib by following the [official Linux installation guide](https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux).

### 2. Clone the repository

```bash
git clone https://github.com/concatenate-this/scheduling.git
cd scheduling
```

### 3. Build the application

```bash
make
```

### 4. Run the simulator

```bash
./scheduler <algorithm>
```

| Command | Algorithm |
|---------|-----------|
| `./scheduler fcfs` | First Come First Served |
| `./scheduler sjf` | Shortest Job First |
| `./scheduler stcf` | Shortest Time-to-Completion First |
| `./scheduler rr` | Round Robin |

### Clean build files

```bash
make clean
```

## Usage

| Control | Action |
|---------|--------|
| `↑` | Increase process count |
| `↓` | Decrease process count |
| Left Mouse Click | Select an input field |
| `0–9` | Enter numerical values |
| `Backspace` | Delete digits in an input field |
| `COMPUTE` | Execute the scheduling algorithm |
| `Backspace` on results screen | Return to the input screen |

## Scheduling Metrics

| Metric | Description |
|--------|-------------|
| Arrival Time (AT) | Time at which a process enters the ready queue |
| Burst Time (BT) | Total CPU execution time required |
| Completion Time (CT) | Time at which a process finishes execution |
| Turnaround Time (TAT) | Total time spent in the system |
| Waiting Time (WT) | Total time spent waiting in the ready queue |

The simulator calculates the following metrics:

```text
Turnaround Time = Completion Time - Arrival Time

Waiting Time = Turnaround Time - Burst Time

Average Waiting Time = Σ WT / n

Average Turnaround Time = Σ TAT / n
```

Where `n` is the total number of processes.

## Example

### Input

| Process | Arrival Time | Burst Time |
|---------|-------------:|-----------:|
| P1 | 0 | 5 |
| P2 | 2 | 4 |
| P3 | 4 | 6 |

### FCFS

```text
0          5         9            15
|    P1    |   P2    |     P3     |
```

| Process | CT | TAT | WT |
|---------|---:|----:|---:|
| P1 | 5 | 5 | 0 |
| P2 | 9 | 7 | 3 |
| P3 | 15 | 11 | 5 |

- Average Waiting Time: **2.67**
- Average Turnaround Time: **7.67**

### Round Robin (Quantum = 2)

```text
0    2    4    6    8    10   11   13   15
| P1 | P2 | P1 | P3 | P2 | P1 | P3 | P3 |
```

| Process | CT | TAT | WT |
|---------|---:|----:|---:|
| P1 | 11 | 11 | 6 |
| P2 | 10 | 8 | 4 |
| P3 | 15 | 11 | 5 |

- Average Waiting Time: **5.00**
- Average Turnaround Time: **10.00**

For this workload, FCFS achieves a lower average waiting time, while Round Robin allows processes to receive CPU time earlier through time slicing.

## Design and Implementation

### Separation of Scheduling Logic and Visualization

The scheduling algorithms are implemented independently of the graphical interface. Each algorithm follows a common function signature defined in `sched.h`.

```c
typedef int (*ComputeFn)(Process *procs, int n, Segment *seg);
```

The selected scheduling function is passed to the shared graphical interface through a function pointer, allowing additional algorithms to be integrated without rewriting the visualization logic.

### Process Representation

Each process maintains its scheduling information, including:

- Process ID
- Arrival time
- Burst time
- Start time
- Finish time
- Waiting time
- Turnaround time

### Execution Segments

The Gantt chart is constructed using execution segments.

```c
typedef struct {
    int pid;
    int start;
    int end;
} Segment;
```

Each segment represents a continuous interval of CPU execution by a process.

This representation allows a single process to appear multiple times in the Gantt chart, supporting preemptive algorithms such as STCF and Round Robin.

### Round Robin Ready Queue

Round Robin uses a circular queue to manage ready processes. Processes arriving during a time slice are added to the queue before the unfinished running process is requeued.

## Limitations

- Maximum of 10 processes per simulation
- Fixed time quantum for Round Robin
- Single-CPU scheduling model
- Integer-based arrival and burst times
- Context-switching overhead is not considered
- Linux-specific build configuration and font path

## Roadmap

- [x] First Come First Served
- [x] Shortest Job First
- [x] Shortest Time-to-Completion First
- [x] Round Robin
- [x] Graphical Gantt chart visualization
- [x] Waiting and turnaround time calculations
- [ ] Configurable time quantum
- [ ] Priority scheduling
- [ ] Multi-Level Feedback Queue (MLFQ)
- [ ] Response time and CPU utilization metrics
- [ ] Side-by-side algorithm comparison
- [ ] Step-by-step execution animation
- [ ] Context-switching overhead simulation

## References

- [Operating Systems: Three Easy Pieces](https://pages.cs.wisc.edu/~remzi/OSTEP/)
- [raylib Documentation](https://www.raylib.com/cheatsheet/cheatsheet.html)

## Author

**Shreya Veni**  
[GitHub](https://github.com/concatenate-this)
