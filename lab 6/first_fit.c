// first_fit.c
#include <stdio.h>


int main() {
   
    int m, n;
    printf("Enter number of blocks: ");
    scanf("%d", &m);
    int block[m], allocBlock[m];
    for (int i = 0; i < m; i++) { printf("Block %d size: ", i); scanf("%d", &block[i]); allocBlock[i] = -1; }

    printf("Enter number of processes: ");
    scanf("%d", &n);
    int proc[n], result[n];
    for (int i = 0; i < n; i++) { printf("Process %d size: ", i); scanf("%d", &proc[i]); result[i] = -1; }

    for (int i = 0; i < n; i++) {               // First-Fit
        for (int j = 0; j < m; j++) {
            if (block[j] >= proc[i]) {
                result[i] = j;                  // allocate here
                block[j] -= proc[i];            // reduce leftover
                allocBlock[j] = i;
                break;
            }
        }
    }

    printf("\nProcess\tSize\tBlock\n");
    for (int i = 0; i < n; i++)
        if (result[i] != -1) printf("P%-6d%-8dB%d\n", i, proc[i], result[i]);
        else                  printf("P%-6d%-8dNot Allocated\n", i, proc[i]);
    return 0;
}
