#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int pno;
    int pri;
    int btime;
    int atime;
    int wtime;
    int ttime;
    int completed;
} Process;

int main() {
    int n, i, j, current_time = 0, completed = 0;
    float total_wt = 0, total_tt = 0;
    Process *p, temp;

    printf("\nNon-Preemptive Priority Scheduling (with Arrival Time)\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);

    p = (Process *) malloc(n * sizeof(Process));

    printf("\nEnter Arrival Time, Burst Time and Priority for each process:\n");
    for (i = 0; i < n; i++) {
        printf("P%d: ", i + 1);
        scanf("%d %d %d", &p[i].atime, &p[i].btime, &p[i].pri);
        p[i].pno = i + 1;
        p[i].completed = 0;
    }

    printf("\nProcess\tAT\tBT\tPriority\tWT\tTAT\n");

    while (completed < n) {
        int idx = -1;
        int min_pri = 9999;

        // Find process with highest priority that has arrived
        for (i = 0; i < n; i++) {
            if (p[i].atime <= current_time && p[i].completed == 0) {
                if (p[i].pri < min_pri) {
                    min_pri = p[i].pri;
                    idx = i;
                }
                else if (p[i].pri == min_pri) {
                    // Tie-breaker: earlier arrival
                    if (p[i].atime < p[idx].atime)
                        idx = i;
                }
            }
        }

        if (idx == -1) {
            // No process arrived yet
            current_time++;
            continue;
        }

        p[idx].wtime = current_time - p[idx].atime;
        if (p[idx].wtime < 0) p[idx].wtime = 0;

        current_time += p[idx].btime;
        p[idx].ttime = p[idx].wtime + p[idx].btime;
        p[idx].completed = 1;
        completed++;

        total_wt += p[idx].wtime;
        total_tt += p[idx].ttime;

        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n", p[idx].pno, p[idx].atime,
               p[idx].btime, p[idx].pri, p[idx].wtime, p[idx].ttime);
    }

    printf("\nAverage Waiting Time: %.2f", total_wt / n);
    printf("\nAverage Turnaround Time: %.2f\n", total_tt / n);

    free(p);
    return 0;
}
