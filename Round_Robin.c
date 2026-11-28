
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, tq;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter the Time Quantum: ");
    scanf("%d", &tq);

    int *pid = malloc(n * sizeof(int));
    int *at = malloc(n * sizeof(int));
    int *bt = malloc(n * sizeof(int));
    int *rem_bt = malloc(n * sizeof(int));
    int *ct = calloc(n, sizeof(int));
    int *tat = malloc(n * sizeof(int));
    int *wt = malloc(n * sizeof(int));
    int *completed = calloc(n, sizeof(int));
    int *inqueue = calloc(n, sizeof(int));
    int *queue = malloc((n + 1) * sizeof(int));

    if (!pid || !at || !bt || !rem_bt || !ct ||
        !tat || !wt || !completed || !inqueue || !queue)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }


    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        printf("Arrival Time of P%d: ", pid[i]);
        scanf("%d", &at[i]);

        printf("Burst Time of P%d: ", pid[i]);
        scanf("%d", &bt[i]);

        rem_bt[i] = bt[i];
    }

    int front = 0, rear = 0 , time = 0, finished = 0;

    int earliest = at[0];

    for (int i = 1; i < n; i++)
    {
        if (at[i] < earliest)
            earliest = at[i];
    }

    time = earliest;

    for (int i = 0; i < n; i++)
    {
        if (at[i] <= time)
        {
            queue[rear] = i;
            rear = (rear + 1) % (n + 1);
            inqueue[i] = 1;
        }
    }

    while (finished < n)
    {
        if (front == rear)
        {
            int next = 999999;
            int idx = -1;

            for (int i = 0; i < n; i++)
            {
                if (completed[i] == 0 && at[i] < next)
                {
                    next = at[i];
                    idx = i;
                }
            }

            time = next;

            queue[rear] = idx;
            rear = (rear + 1) % (n + 1);
            inqueue[idx] = 1;
        }

        int current = queue[front];
        front = (front + 1) % (n + 1);

        if (rem_bt[current] > tq)
        {
            time += tq;
            rem_bt[current] -= tq;
        }
        else
        {
            time += rem_bt[current];
            rem_bt[current] = 0;
            completed[current] = 1;
            ct[current] = time;
            finished++;
        }

        for (int i = 0; i < n; i++)
        {
            if (completed[i] == 0 &&
                inqueue[i] == 0 &&
                at[i] <= time)
            {
                queue[rear] = i;
                rear = (rear + 1) % (n + 1);
                inqueue[i] = 1;
            }
        }

        if (completed[current] == 0)
        {
            queue[rear] = current;
            rear = (rear + 1) % (n + 1);
        }
    }

    int total_tat = 0, total_wt = 0;

    printf("\n");
    printf("%-8s %-8s %-8s %-12s %-12s %-10s\n",
           "Process", "AT", "BT", "CT", "TAT", "WT");

    for (int i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        total_tat += tat[i];
        total_wt += wt[i];

        printf("P%-7d %-8d %-8d %-12d %-12d %-10d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Turnaround Time : %.2f\n",
           (float)total_tat / n);

    printf("Average Waiting Time : %.2f\n",
           (float)total_wt / n);

    free(pid);
    free(at);
    free(bt);
    free(rem_bt);
    free(ct);
    free(tat);
    free(wt);
    free(completed);
    free(inqueue);
    free(queue);

    return 0;
}
