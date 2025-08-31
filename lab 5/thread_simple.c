/*
===========================================================
Program: thread_simple.c
Question: 1. A simple implementation of thread
===========================================================
*/

#include <stdio.h>
#include <pthread.h>

void* worker(void* arg) {
    (void)arg;
    printf("Hello from worker thread! (pthread_t=%lu)\n", (unsigned long)pthread_self());
    return NULL;
}

int main(void) {
printf("Biddhyasaud-MacBook-Pro OS cd /Users/OS/lab 5/Q.1\n");
    pthread_t th;
    printf("Main: creating a thread…\n");
    if (pthread_create(&th, NULL, worker, NULL) != 0) {
        perror("pthread_create");
        return 1;
    }
    pthread_join(th, NULL);
    printf("Main: thread finished. Exiting.\n");
    return 0;
}
