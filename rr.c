#include "sched.h"

#define QUANTUM 2

int computeRR(Process *procs, int n, Segment *seg) {
    int rem[MAX_PROCESSES];
    int order[MAX_PROCESSES];
    int queue[MAX_PROCESSES];

    int front = 0, rear = 0, count = 0;
    int t = 0, completed = 0, nseg = 0, next = 0;

    for (int i = 0; i < n; i++) {
        rem[i] = procs[i].burst;
        procs[i].start = -1;
        order[i] = i;
    }

    // Sort process indices by arrival time
    for (int i = 1; i < n; i++) {
        int key = order[i];
        int j = i - 1;

        while (j >= 0 &&
               procs[order[j]].arrival > procs[key].arrival) {
            order[j + 1] = order[j];
            j--;
        }

        order[j + 1] = key;
    }

    while (completed < n) {

        // Advance time if CPU is idle
        if (count == 0 && next < n &&
            t < procs[order[next]].arrival) {
            t = procs[order[next]].arrival;
        }

        // Enqueue newly arrived processes
        while (next < n &&
               procs[order[next]].arrival <= t) {
            queue[rear] = order[next++];
            rear = (rear + 1) % MAX_PROCESSES;
            count++;
        }

        if (count == 0) continue;

        // Dequeue process
        int idx = queue[front];
        front = (front + 1) % MAX_PROCESSES;
        count--;

        if (procs[idx].start == -1)
            procs[idx].start = t;

        // Execute for one quantum or until completion
        int run = rem[idx] < QUANTUM ? rem[idx] : QUANTUM;

        seg[nseg++] = (Segment){
            procs[idx].pid,
            t,
            t + run
        };

        t += run;
        rem[idx] -= run;

        // Enqueue arrivals during this time slice
        while (next < n &&
               procs[order[next]].arrival <= t) {
            queue[rear] = order[next++];
            rear = (rear + 1) % MAX_PROCESSES;
            count++;
        }

        if (rem[idx] == 0) {
            completed++;

            procs[idx].finish = t;
            procs[idx].turnaround = t - procs[idx].arrival;
            procs[idx].waiting =
                procs[idx].turnaround - procs[idx].burst;
        } else {
            // Move unfinished process to back of queue
            queue[rear] = idx;
            rear = (rear + 1) % MAX_PROCESSES;
            count++;
        }
    }

    return nseg;
}