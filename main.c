#include <stdio.h>


// ================= MAIN MENU =================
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
            // case 1: addProcess(); break;
            // case 2: displayProcesses(); break;
            // case 3: roundRobin(); break;
            // case 4: dequeScheduling(); break;
            case 5:
                printf("Exiting... Thank You!\n");
                return 0;
            default:
                printf("Enter correct input!\n");
        }
    }
}
