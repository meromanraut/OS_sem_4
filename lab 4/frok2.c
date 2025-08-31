/*
===========================================================
Program: fork_2.c
Question: Program to create process using fork and print process ID
===========================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    printf("Biddhyasaud-MacBook-Pro OS cd /Users/OS/lab 4/Q.4\n");
    pid_t pid;

    pid = fork(); // Create a new process

    if (pid < 0) {
        printf("Fork failed!\n");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        printf("Child Process:\n");
        printf("PID: %d, Parent PID: %d\n", getpid(), getppid());
    }
    else {
        // Parent process
        printf("Parent Process:\n");
        printf("PID: %d, Child PID: %d\n", getpid(), pid);
    }

    return 0;
}
