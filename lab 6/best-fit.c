// best_fit.c
#include <stdio.h>
#include <limits.h>

int main() {
    printf("biddhyasaudOS cd /Users/biddhyasaud/OS/lab 7/best_fit\n");
    int m, n;
    printf("Enter number of blocks: ");
    scanf("%d", &m);
    int block[m];
    for (int i = 0; i < m; i++) { printf("Block %d size: ", i); scanf("%d", &block[i]); }

    printf("Enter number of processes: ");
    scanf("%d", &n);
    int proc[n], result[n];
    for (int i = 0; i < n; i++) { printf("Process %d size: ", i); scanf("%d", &proc[i]); result[i] = -1; }

    for (int i = 0; i < n; i++) {                 // Best-Fit
        int best = -1, bestLeft = INT_MAX;
        for (int j = 0; j < m; j++) {
            if (block[j] >= proc[i] && block[j] - proc[i] < bestLeft) {
                best = j; bestLeft = block[j] - proc[i];
            }
        }
        if (best != -1) { result[i] = best; block[best] -= proc[i]; }
    }

    printf("\nProcess\tSize\tBlock\n");
    for (int i = 0; i < n; i++)
        if (result[i] != -1) printf("P%-6d%-8dB%d\n", i, proc[i], result[i]);
        else                  printf("P%-6d%-8dNot Allocated\n", i, proc[i]);
    return 0;
}
