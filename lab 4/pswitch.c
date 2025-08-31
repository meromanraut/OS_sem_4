/*
===========================================================
Program: pswitch.c
Question: Program to check the state and analyze the output
===========================================================
*/

#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Biddhyasaud-MacBook-Pro OS cd /Users/OS/lab 4/Q.5\n");
    printf("Process ID: %d\n", getpid());
    printf("Sleeping for 20 seconds... Check the process state using ps command.\n");
    sleep(20); // Keep process alive for observation
    printf("Process finished.\n");
    return 0;
}
