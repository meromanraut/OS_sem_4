// fifo_page.c
#include <stdio.h>

int main() {
    printf("biddhyasaudOS cd /Users/biddhyasaud/OS/lab 7/FIFO_PAGE_REp\n");
    int frames, n;
    printf("Frames: "); scanf("%d", &frames);
    printf("Length of reference string: "); scanf("%d", &n);

    int ref[n];
    for (int i = 0; i < n; i++) { printf("ref[%d]: ", i); scanf("%d", &ref[i]); }

    int f[50]; for (int i = 0; i < frames; i++) f[i] = -1;
    int front = 0, faults = 0;

    for (int i = 0; i < n; i++) {
        int hit = 0;
        for (int j = 0; j < frames; j++) if (f[j] == ref[i]) { hit = 1; break; }
        if (!hit) { f[front] = ref[i]; front = (front + 1) % frames; faults++; }

        printf("Use %d -> [", ref[i]);
        for (int j = 0; j < frames; j++) printf("%s%d", j?", ":"", f[j]);
        printf("]\n");
    }
    printf("Page faults: %d\n", faults);
    return 0;
}
