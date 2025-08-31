/*
===========================================================
Program: sum_threads.c
Question: 4. Program using threads that prints sum of numbers 
           up to given positive number n
===========================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#ifndef NUM_THREADS
#define NUM_THREADS 4
#endif

typedef struct {
    long long start;
    long long end;
    long long partial;
} Task;

void* sum_range(void* arg) {
    Task* t = (Task*)arg;
    long long s = 0;
    for (long long i = t->start; i <= t->end; i++) s += i;
    t->partial = s;
    return NULL;
}

int main(void) {
printf("Biddhyasaud-MacBook-Pro OS cd /Users/OS/lab 5/Q.4\n");
    long long n;
    printf("Enter a positive n: ");
    if (scanf("%lld", &n) != 1 || n <= 0) {
        fprintf(stderr, "Invalid input. n must be positive.\n");
        return 1;
    }

    int threads = NUM_THREADS;
    if (n < threads) threads = (int)n; // avoid empty ranges

    pthread_t th[threads];
    Task tasks[threads];

    long long base = n / threads;
    long long rem  = n % threads;
    long long cur  = 1;

    for (int i = 0; i < threads; i++) {
        long long len = base + (i < rem ? 1 : 0);
        tasks[i].start = cur;
        tasks[i].end   = cur + len - 1;
        tasks[i].partial = 0;
        cur += len;

        if (pthread_create(&th[i], NULL, sum_range, &tasks[i]) != 0) {
            perror("pthread_create");
            return 1;
        }
    }

    long long total = 0;
    for (int i = 0; i < threads; i++) {
        pthread_join(th[i], NULL);
        total += tasks[i].partial;
    }

    printf("Sum of numbers from 1 to %lld = %lld\n", n, total);
    return 0;
}
