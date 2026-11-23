#include <stdio.h>
#include <stdbool.h>

#define MAX 100
#define TQ 2

typedef struct {
    int pid, at, bt, rt, queue, ct, tat, wt;
    bool in_q1;
} Process;

int q1[MAX + 1], front = 0, rear = 0;

void enqueue(int idx) {
    q1[rear] = idx;
    rear = (rear + 1) % (MAX + 1);
}

int dequeue() {
    int idx = q1[front];
    front = (front + 1) % (MAX + 1);
    return idx;
}

bool isEmpty() {
    return front == rear;
}

void sortByArrival(Process p[], int n) {
    for (int i = 0; i < n - 1; i++) {


        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].at > p[j + 1].at ||
               (p[j].at == p[j + 1].at && p[j].pid > p[j + 1].pid)) {
                Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

void sortByPID(Process p[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].pid > p[j + 1].pid) {
                Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

int main() {
    int n;
    Process p[MAX];

    printf("Enter total number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid number of processes.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nProcess P%d\n", p[i].pid);
        printf("  Queue (1 for RR, 2 for FCFS): ");
        scanf("%d", &p[i].queue);
        printf("  Arrival Time: ");
        scanf("%d", &p[i].at);
        printf("  Burst Time: ");
        scanf("%d", &p[i].bt);

        p[i].rt = p[i].bt;
        p[i].ct = 0;
        p[i].tat = 0;
        p[i].wt = 0;
        p[i].in_q1 = false;
    }

    sortByArrival(p, n);

    int completed = 0, current_time = 0, curr_q1_idx = -1, q1_slice = 0;

    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (p[i].at == current_time && p[i].queue == 1 && !p[i].in_q1 && p[i].rt > 0) {
                enqueue(i);
                p[i].in_q1 = true;
            }
        }
        if (curr_q1_idx == -1 && !isEmpty()) {
            curr_q1_idx = dequeue();
            p[curr_q1_idx].in_q1 = false;
            q1_slice = 0;
        }

        if (curr_q1_idx != -1) {
            p[curr_q1_idx].rt--;
            q1_slice++;
            current_time++;

            for (int i = 0; i < n; i++) {
                if (p[i].at == current_time && p[i].queue == 1 && !p[i].in_q1 && p[i].rt > 0) {
                    enqueue(i);
                    p[i].in_q1 = true;
                }
            }

            if (p[curr_q1_idx].rt == 0) {
                p[curr_q1_idx].ct = current_time;
                p[curr_q1_idx].tat = p[curr_q1_idx].ct - p[curr_q1_idx].at;
                p[curr_q1_idx].wt = p[curr_q1_idx].tat - p[curr_q1_idx].bt;
                completed++;
                curr_q1_idx = -1;
                q1_slice = 0;
            } else if (q1_slice == TQ) {
                enqueue(curr_q1_idx);
                p[curr_q1_idx].in_q1 = true;
                curr_q1_idx = -1;
                q1_slice = 0;
            }
            continue;
        }

        int q2_idx = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].queue == 2 && p[i].at <= current_time && p[i].rt > 0) {
                q2_idx = i;
                break;
            }
        }

        if (q2_idx != -1) {
            p[q2_idx].rt--;
            current_time++;

            if (p[q2_idx].rt == 0) {
                p[q2_idx].ct = current_time;
                p[q2_idx].tat = p[q2_idx].ct - p[q2_idx].at;
                p[q2_idx].wt = p[q2_idx].tat - p[q2_idx].bt;
                completed++;
            }
        } else {
            current_time++;
        }
    }

    sortByPID(p, n);

    float total_tat = 0, total_wt = 0;

    printf("\n") ;
    printf("PID\tQueue\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        total_tat += p[i].tat;
        total_wt += p[i].wt;
        printf("P%d\tQ%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].queue, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }


    printf ("\n") ;
    printf("Average Turnaround Time : %.2f\n", total_tat / n);
    printf("Average Waiting Time    : %.2f\n", total_wt / n);

    return 0;
}


