// stcf.c - Shortest Time-to-Completion First (preemptive SJF)
#include "sched.h"

int computeSTCF(Process *procs, int n, Segment *seg) {
    int rem[MAX_PROCESSES];
    for (int i = 0; i < n; i++) {
        rem[i] = procs[i].burst;
        procs[i].start = -1;               // not started yet
    }

    int completed = 0, t = 0, nseg = 0, last = -1;

    while (completed < n) {
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (procs[i].arrival > t || rem[i] <= 0) continue;
            if (idx == -1 || rem[i] < rem[idx]) { idx = i; continue; }
            // tie: keep the running process; otherwise earliest arrival wins
            if (rem[i] == rem[idx] && idx != last &&
                (i == last || procs[i].arrival < procs[idx].arrival))
                idx = i;
        }

        if (idx == -1) { last = -1; t++; continue; }      // CPU idle

        if (procs[idx].start == -1) procs[idx].start = t;

        if (nseg && seg[nseg-1].pid == procs[idx].pid && seg[nseg-1].end == t)
            seg[nseg-1].end = t + 1;                       // extend current slice
        else
            seg[nseg++] = (Segment){ procs[idx].pid, t, t + 1 };

        last = idx;
        rem[idx]--;
        t++;

        if (rem[idx] == 0) {
            completed++;
            procs[idx].finish = t;
            procs[idx].turnaround = t - procs[idx].arrival;
            procs[idx].waiting= procs[idx].turnaround - procs[idx].burst;
        }
    }
    return nseg;      // no sorting: procs[] stays in input order
}
