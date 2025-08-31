// lru_page.c
#include <stdio.h>
#include <limits.h>

int main() {
    printf("biddhyasaudOS cd /Users/biddhyasaud/OS/lab 7/LRU\n");
    int frames, n;
    printf("Frames: "); scanf("%d", &frames);
    printf("Length of reference string: "); scanf("%d", &n);
    int ref[n];
    for (int i = 0; i < n; i++) { printf("ref[%d]: ", i); scanf("%d", &ref[i]); }

    int f[50], lastUsed[50];
    for (int i = 0; i < frames; i++) { f[i] = -1; lastUsed[i] = -1; }
    int faults = 0;

    for (int t = 0; t < n; t++) {
        int page = ref[t], hit = 0;
        for (int j = 0; j < frames; j++) if (f[j] == page) { hit = 1; lastUsed[j] = t; break; }

        if (!hit) {
            int pos = -1, oldest = INT_MAX;
            for (int j = 0; j < frames; j++) {
                if (f[j] == -1) { pos = j; break; }
                if (lastUsed[j] < oldest) { oldest = lastUsed[j]; pos = j; }
            }
            f[pos] = page; lastUsed[pos] = t; faults++;
        }

        printf("Use %d -> [", page);
        for (int j = 0; j < frames; j++) printf("%s%d", j?", ":"", f[j]);
        printf("]\n");
    }
    printf("Page faults: %d\n", faults);
    return 0;
}
