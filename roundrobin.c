#include <stdio.h>

int main() {
    int n, timeQuantum;
    int burstTime[20], remainingTime[20];
    int waitingTime[20] = {0}, turnaroundTime[20] = {0};
    int totalTime = 0, i, completed = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter burst times:\n");
    for(i = 0; i < n; i++) {
        printf("P%d: ", i + 1);
        scanf("%d", &burstTime[i]);
        remainingTime[i] = burstTime[i];
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &timeQuantum);

    while(completed < n) {
        for(i = 0; i < n; i++) {
            if(remainingTime[i] > 0) {
                if(remainingTime[i] <= timeQuantum) {
                    totalTime += remainingTime[i];
                    remainingTime[i] = 0;
                    turnaroundTime[i] = totalTime;
                    waitingTime[i] = turnaroundTime[i] - burstTime[i];
                    completed++;
                } else {
                    remainingTime[i] -= timeQuantum;
                    totalTime += timeQuantum;
                }
            }
        }
    }

    float avgWT = 0, avgTAT = 0;

    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for(i = 0; i < n; i++) {
        avgWT += waitingTime[i];
        avgTAT += turnaroundTime[i];
        printf("P%d\t%d\t\t%d\t\t%d\n",
               i + 1, burstTime[i], waitingTime[i], turnaroundTime[i]);
    }

    printf("\nAverage Waiting Time = %.2f", avgWT / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgTAT / n);

    return 0;
}