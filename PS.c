#include <stdio.h>

struct Process {
    char name[20];
    int at, bt, priority, ct, tat, wt, completed;
};

int main() {
    int n;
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
        printf("Priority (lower number = higher priority): ");
        scanf("%d", &p[i].priority);
        p[i].completed = 0;
        totalBT += p[i].bt;
    }

    int completed = 0, time = 0;

    while(completed < n) {
        int idx = -1;
        int highest = 9999;

        for(int i = 0; i < n; i++) {
            if(p[i].at <= time && p[i].completed == 0) {
                if(p[i].priority < highest) {
                    highest = p[i].priority;
                    idx = i;
                }
            }
        }

        if(idx != -1) {
            time += p[idx].bt;
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            p[idx].completed = 1;

            totalWT += p[idx].wt;
            totalTAT += p[idx].tat;
            completed++;
        } else {
            time++;
        }
    }

    printf("\nName\tAT\tBT\tPriority\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++) {
        printf("%s\t%d\t%d\t%d\t\t%d\t%d\t%d\n",
            p[i].name, p[i].at, p[i].bt, p[i].priority,
            p[i].ct, p[i].tat, p[i].wt);
    }

    printf("\nPerformance Analysis:\n");
    printf("Average WT = %.2f\n", (float)totalWT/n);
    printf("Average TAT = %.2f\n", (float)totalTAT/n);
    printf("Throughput = %.2f\n", n/time);
    printf("CPU Utilization = %.2f%%\n", (totalBT/time)*100);

    return 0;
}
