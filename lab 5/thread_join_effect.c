/*
===========================================================
Program: thread_join_effect.c
Question: 2. Execute the program and analyze the output; 
          what changes will be in your output when you remove 
          the last two lines (pthread_join), if any change? Give reason.
===========================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

// Toggle this to 0 to simulate "removing" pthread_join lines
#define WITH_JOIN 1

void* slow_worker(void* arg) {
    (void)arg;
    for (int i = 1; i <= 5; i++) {
        printf("Worker: step %d/5\n", i);
        sleep(1); // simulate work
    }
    printf("Worker: done.\n");
    return NULL;
}

int main(void) {
printf("Biddhyasaud-MacBook-Pro OS cd /Users/OS/lab 5/Q.2\n");
    pthread_t th;
    printf("Main: start\n");

    if (pthread_create(&th, NULL, slow_worker, NULL) != 0) {
        perror("pthread_create");
        return 1;
    }

#if WITH_JOIN
    // The "last two lines" typically mean joining the thread and printing a final message.
    pthread_join(th, NULL);
    printf("Main: joined worker and exiting cleanly.\n");
#else
    // Simulates removing pthread_join: main ends immediately.
    // Effect: Process may terminate BEFORE worker prints all lines,
    // so output becomes truncated/nondeterministic.
    printf("Main: NOT joining, exiting now.\n");
#endif

    return 0;
}
