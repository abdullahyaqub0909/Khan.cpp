#include <stdio.h>

int main() {
    int NR, NP;
    printf("Enter the number of resources: ");
    scanf("%d", &NR);
    printf("Enter the number of processes: ");
    scanf("%d", &NP);

    char PN[NP]; // process names
    char RN[NR]; // resource names

    // Input process names
    for (int i = 0; i < NP; i++) {
        printf("Enter the name of process %d: ", i+1);
        scanf(" %c", &PN[i]); // use %c for single character name
    }

    // Input resource names
    for (int i = 0; i < NR; i++) {
        printf("Enter the name of resource %d: ", i+1);
        scanf(" %c", &RN[i]);
    }

    int alloc[NP][NR]; // allocation matrix
    int req[NP][NR];   // request matrix
    int finish[NP];    // to track finished processes

    // Input allocation and requests
    for (int i = 0; i < NP; i++) {
        printf("Enter allocations for process %c (1 if holds, 0 otherwise): ", PN[i]);
        for (int j = 0; j < NR; j++) scanf("%d", &alloc[i][j]);

        printf("Enter requests for process %c (1 if requests, 0 otherwise): ", PN[i]);
        for (int j = 0; j < NR; j++) scanf("%d", &req[i][j]);

        finish[i] = 0; // initially not finished
    }

    // Display Resource Allocation Graph
    printf("\nResource Allocation Graph:\n");
    for (int i = 0; i < NP; i++) {
        printf("%c holds: ", PN[i]);
        for (int j = 0; j < NR; j++) if (alloc[i][j]) printf("%c ", RN[j]);
        printf("and requests: ");
        for (int j = 0; j < NR; j++) if (req[i][j]) printf("%c ", RN[j]);
        printf("\n");
    }

    // Deadlock detection
    int changed;
    do {
        changed = 0;
        for (int i = 0; i < NP; i++) {
            if (!finish[i]) {
                int canFinish = 1;
                for (int j = 0; j < NR; j++)
                    if (req[i][j] && !alloc[i][j]) canFinish = 0;

                if (canFinish) {
                    finish[i] = 1;
                    changed = 1;
                }
            }
        }
    } while (changed);

    // Check deadlocked processes
    int deadlock = 0;
    printf("\nDeadlock status:\n");
    for (int i = 0; i < NP; i++) {
        if (!finish[i]) {
            printf("Process %c is deadlocked.\n", PN[i]);
            deadlock = 1;
        }
    }
    if (!deadlock) printf("No deadlock detected.\n");

    return 0;
}
