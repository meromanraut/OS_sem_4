// optimal_page.c
#include <stdio.h>
#include <limits.h>

int main() {
    printf("biddhyasaudOS cd /Users/biddhyasaud/OS/lab 7/optimal\n");
    int frames, n;
    printf("Frames: "); scanf("%d", &frames);
    printf("Length of reference string: "); scanf("%d", &n);
    int ref[n];
    for (int i = 0; i < n; i++) { printf("ref[%d]: ", i); scanf("%d", &ref[i]); }

    int f[50]; for (int i = 0; i < frames; i++) f[i] = -1;
    int faults = 0;

    for (int i = 0; i < n; i++) {
        int hit = 0;
        for (int j = 0; j < frames; j++) if (f[j] == ref[i]) { hit = 1; break; }

        if (!hit) {
            int pos = -1, farthest = -1;
            for (int j = 0; j < frames; j++) {
                if (f[j] == -1) { pos = j; break; }           // empty slot
                int k, next = INT_MAX;
                for (k = i + 1; k < n; k++) if (ref[k] == f[j]) { next = k; break; }
                if (next == INT_MAX) { pos = j; break; }       // never used again
                if (next > farthest) { farthest = next; pos = j; }
            }
            f[pos] = ref[i]; faults++;
        }

        printf("Use %d -> [", ref[i]);
        for (int j = 0; j < frames; j++) printf("%s%d", j?", ":"", f[j]);
        printf("]\n");
    }
    printf("Page faults: %d\n", faults);
    return 0;
}
