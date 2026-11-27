#include <stdio.h>

#define MAX 50

struct Process {
    int pid;
    int arrival;
    int burst;
    int urgent; // Urgent (Front) =1, Normal (Rear) = 0
};

struct Process p[MAX];
int n = 0;

int cq[MAX];
int cqFront = -1, cqRear = -1;

void enqueue(int x) {
    if ((cqRear + 1) % MAX == cqFront) {
        printf("Queue Full\n");
        return;
    }
    if (cqFront == -1)
        cqFront = cqRear = 0;
    else
        cqRear = (cqRear + 1) % MAX;

    cq[cqRear] = x;
}

int dequeue() {
    if (cqFront == -1)
        return -1;

    int x = cq[cqFront];
    if (cqFront == cqRear)
        cqFront = cqRear = -1;
    else
        cqFront = (cqFront + 1) % MAX;

    return x;
}

int dq[MAX];
int dqFront = -1, dqRear = -1;

void insertRear(int x) {
    if ((dqRear + 1) % MAX == dqFront) {
        printf("Deque Full\n");
        return;
    }
    if (dqFront == -1)
        dqFront = dqRear = 0;
    else
        dqRear = (dqRear + 1) % MAX;

    dq[dqRear] = x;
}

void insertFront(int x) {
    if ((dqRear + 1) % MAX == dqFront) {
        printf("Deque Full\n");
        return;
    }
    if (dqFront == -1)
        dqFront = dqRear = 0;
    else
        dqFront = (dqFront - 1 + MAX) % MAX;

    dq[dqFront] = x;
}

int deleteFront() {
    if (dqFront == -1)
        return -1;

    int x = dq[dqFront];
    if (dqFront == dqRear)
        dqFront = dqRear = -1;
    else
        dqFront = (dqFront + 1) % MAX;

    return x;
}

int deleteRear() {
    if (dqFront == -1)
        return -1;

    int x = dq[dqRear];
    if (dqFront == dqRear)
        dqFront = dqRear = -1;
    else
        dqRear = (dqRear - 1 + MAX) % MAX;

    return x;
}

void addProcess() {
    if (n == MAX) {
        printf("Maximum process limit reached!\n");
        return;
    }

    printf("Enter Process ID: ");
    scanf("%d", &p[n].pid);

    printf("Enter Arrival Time: ");
    scanf("%d", &p[n].arrival);

    printf("Enter Burst Time: ");
    scanf("%d", &p[n].burst);

    printf("Process Type (1 = Urgent, 0 = Normal): ");
    scanf("%d", &p[n].urgent);

    if (p[n].arrival < 0 || p[n].burst <= 0 || (p[n].urgent != 0 && p[n].urgent != 1)) {
        printf("Invalid input! Process not added.\n");
        return;
    }

    n++;
    printf("Process Added Successfully!\n");
}

void displayProcesses() {
    if (n == 0) {
        printf("No Processes Available!\n");
        return;
    }

    printf("\nPID\tArrival\tBurst\tType\n");
    printf("--------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%s\n",
               p[i].pid, p[i].arrival, p[i].burst,
               p[i].urgent == 1 ? "Urgent" : "Normal");
    }
}

int main() {
    int choice = 0;

    while (true) {
        printf("\n=========================================\n");
        printf("     CPU PROCESS SCHEDULING SIMULATOR    \n");
        printf("=========================================\n");
        printf("1. Add Process\n");
        printf("2. Display Processes\n");
        printf("3. Round Robin Scheduling (Circular Queue)\n");
        printf("4. Urgent/Normal Scheduling (Deque)\n");
        printf("5. Exit\n");
        printf("\nEnter your choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1: addProcess(); break;
            case 2: displayProcesses(); break;
            case 3: roundRobin(); break;
            case 4: dequeScheduling(); break;
            case 5:
                printf("Exiting... Thank You!\n");
                return 0;
            default:
                printf("Enter correct input!\n");
        }
    }
}
