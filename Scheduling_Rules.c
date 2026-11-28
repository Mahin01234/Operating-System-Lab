
#include <stdio.h>

int main()
{
    int n, i, j, tq = 2;
    int pid[20], at[20], bt[20], q[20];
    int rem[20], ct[20], tat[20], wt[20];
    int time = 0, finished = 0;
    int total_tat = 0, total_wt = 0;


    printf("Enter number of processes: ");
    scanf("%d", &n);


    for (i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        printf("\nProcess P%d\n", pid[i]);

        printf("Arrival Time: ");
        scanf("%d", &at[i]);

        printf("Burst Time: ");
        scanf("%d", &bt[i]);

        printf("Queue: ");
        scanf("%d", &q[i]);

        rem[i] = bt[i];
    }

    time = at[0];

    for (i = 1; i < n; i++)
    {
        if (at[i] < time)
            time = at[i];
    }

    while (1)
    {
        int executed = 0;

        for (i = 0; i < n; i++)
        {
            if (q[i] == 1 && rem[i] > 0 && at[i] <= time)
            {
                executed = 1;

                if (rem[i] > tq)
                {
                    time += tq;
                    rem[i] -= tq;
                }
                else
                {
                    time += rem[i];
                    rem[i] = 0;
                    ct[i] = time;
                    finished++;
                }
            }
        }

        if (executed == 0)
        {
            int pending = 0;

            for (i = 0; i < n; i++)
            {
                if (q[i] == 1 && rem[i] > 0)
                {
                    pending = 1;

                    if (at[i] > time)
                        time = at[i];

                    break;
                }
            }

            if (pending == 0)
                break;
        }
    }

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (q[j] == 2 && q[j + 1] == 2 &&
                at[j] > at[j + 1])
            {
                int temp;

                temp = at[j];
                at[j] = at[j + 1];
                at[j + 1] = temp;

                temp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp;

                temp = pid[j];
                pid[j] = pid[j + 1];
                pid[j + 1] = temp;

                temp = q[j];
                q[j] = q[j + 1];
                q[j + 1] = temp;

                temp = ct[j];
                ct[j] = ct[j + 1];
                ct[j + 1] = temp;
            }
        }
    }

    for (i = 0; i < n; i++)
    {
        if (q[i] == 2)
        {
            if (time < at[i])
                time = at[i];

            time += bt[i];
            ct[i] = time;
        }
    }


    printf("\nProcess\tAT\tBT\tQueue\tCT\tTAT\tWT\n");

    for (i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        total_tat += tat[i];
        total_wt += wt[i];

        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], q[i],
               ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Time = %.2f",
           (float)total_tat / n);

    printf("\nAverage Waiting Time = %.2f\n",
           (float)total_wt / n);

    return 0;
}

