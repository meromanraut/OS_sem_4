/*
===========================================================
Program: keyword_validator.c
Question: 3. Program that have two threads, one reads a word 
           from keyboard and another checks for valid word 
           (use your own word list, at least 10, to check validity)
===========================================================
*/

#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_WORD 128

static const char* WORDLIST[] = {
    "thread", "process", "mutex", "semaphore", "deadlock",
    "scheduling", "paging", "fragmentation", "throughput", "latency",
    "context", "priority"
};
static const int WORDCOUNT = (int)(sizeof(WORDLIST)/sizeof(WORDLIST[0]));

char shared_word[MAX_WORD];
int word_ready = 0;

pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  cv  = PTHREAD_COND_INITIALIZER;

static int ieq(const char* a, const char* b) { // case-insensitive strcmp == 0 ?
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

void* reader_thread(void* arg) {
    (void)arg;
    char buf[MAX_WORD];
    printf("Enter a word: ");
    if (scanf("%127s", buf) != 1) {
        fprintf(stderr, "Input error.\n");
        return NULL;
    }

    pthread_mutex_lock(&mtx);
    strncpy(shared_word, buf, MAX_WORD - 1);
    shared_word[MAX_WORD - 1] = '\0';
    word_ready = 1;
    pthread_cond_signal(&cv);
    pthread_mutex_unlock(&mtx);
    return NULL;
}

void* validator_thread(void* arg) {
    (void)arg;
    pthread_mutex_lock(&mtx);
    while (!word_ready) {
        pthread_cond_wait(&cv, &mtx);
    }
    char local[MAX_WORD];
    strncpy(local, shared_word, MAX_WORD);
    pthread_mutex_unlock(&mtx);

    int valid = 0;
    for (int i = 0; i < WORDCOUNT; i++) {
        if (ieq(local, WORDLIST[i])) { valid = 1; break; }
    }

    if (valid) {
        printf("Result: '%s' is a VALID keyword \n", local);
    } else {
        printf("Result: '%s' is NOT in the keyword list \n", local);
        printf("Hint: Try one of: thread, process, mutex, semaphore, deadlock,\n");
        printf("      scheduling, paging, fragmentation, throughput, latency, context, priority\n");
    }
    return NULL;
}

int main(void) {
printf("Biddhyasaud-MacBook-Pro OS cd /Users/OS/lab 5/Q.3\n");
    pthread_t t1, t2;
    if (pthread_create(&t1, NULL, reader_thread, NULL) != 0 ||
        pthread_create(&t2, NULL, validator_thread, NULL) != 0) {
        perror("pthread_create");
        return 1;
    }
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}
