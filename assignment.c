#include <stdio.h>

struct Process {
    char pid[5];
    int at, bt, pr;
    int wt, tat, ct;
    int completed;
};

int main() {
    int n;

    printf("Enter number of processes: ");
    fflush(stdout);
    scanf("%d", &n);

    struct Process p[n];

    // Input section
    for (int i = 0; i < n; i++) {
        printf("Enter PID, Arrival Time, Burst Time, Priority for Process %d: ", i + 1);
        fflush(stdout);
        scanf("%s %d %d %d", p[i].pid, &p[i].at, &p[i].bt, &p[i].pr);
        p[i].completed = 0;
    }

    int time = 0, completed = 0;

    // Scheduling logic
    while (completed < n) {
        int idx = -1;
        int highestPriority = 999999;

        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].completed == 0) {

                if (p[i].pr < highestPriority) {
                    highestPriority = p[i].pr;
                    idx = i;
                }
                else if (p[i].pr == highestPriority) {
                    if (p[i].at < p[idx].at) {
                        idx = i;
                    }
                }
            }
        }

        if (idx != -1) {
            time += p[idx].bt;

            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;

            p[idx].completed = 1;
            completed++;
        } else {
            time++; // CPU idle
        }
    }

    float total_wt = 0, total_tat = 0;

    printf("\nProcess\tAT\tBT\tPR\tCT\tTAT\tWT\n");

    for (int i = 0; i < n; i++) {
        printf("%s\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].bt, p[i].pr,
               p[i].ct, p[i].tat, p[i].wt);

        total_wt += p[i].wt;
        total_tat += p[i].tat;
    }

    printf("\nAverage Waiting Time: %.2f\n", total_wt / n);
    printf("Average Turnaround Time: %.2f\n", total_tat / n);

    return 0;
}
