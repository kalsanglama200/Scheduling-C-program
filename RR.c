#include <stdio.h>

struct Process {
    char name[20];
    int at, bt, remaining, ct, tat, wt;
};

int main() {
    int n, tq;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    int totalWT = 0, totalTAT = 0;
    float totalBT = 0;

    for(int i = 0; i < n; i++) {
        printf("\nProcess %d Name: ", i+1);
        scanf("%s", p[i].name);
        printf("Arrival Time: ");
        scanf("%d", &p[i].at);
        printf("Burst Time: ");
        scanf("%d", &p[i].bt);
        p[i].remaining = p[i].bt;
        totalBT += p[i].bt;
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    int completed = 0, time = 0;

    while(completed < n) {
        for(int i = 0; i < n; i++) {
            if(p[i].remaining > 0 && p[i].at <= time) {
                if(p[i].remaining <= tq) {
                    time += p[i].remaining;
                    p[i].remaining = 0;
                    p[i].ct = time;
                    completed++;
                } else {
                    p[i].remaining -= tq;
                    time += tq;
                }
            }
        }
    }

    for(int i = 0; i < n; i++) {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
        totalWT += p[i].wt;
        totalTAT += p[i].tat;
    }

    printf("\nName\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++) {
        printf("%s\t%d\t%d\t%d\t%d\t%d\n",
            p[i].name, p[i].at, p[i].bt,
            p[i].ct, p[i].tat, p[i].wt);
    }

    printf("\nPerformance Analysis:\n");
    printf("Average WT = %.2f\n", (float)totalWT/n);
    printf("Average TAT = %.2f\n", (float)totalTAT/n);
    printf("Throughput = %.2f\n", n/time);
    printf("CPU Utilization = %.2f%%\n", (totalBT/time)*100);

    return 0;
}
