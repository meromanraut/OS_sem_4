/*
===========================================================
Program: pstat.c
Question: Execute the program and issue the command ps -el 
          three times in every 10 seconds and analyze their output
===========================================================
*/

#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Biddhyasaud-MacBook-Pro OS cd /Users/OS/lab 4/Q.6\n");
    printf("Process ID: %d\n", getpid());
    printf("Run 'ps -el' in another terminal every 10 seconds to monitor this process.\n");
    
    for (int i = 0; i < 3; i++) {
        printf("Iteration %d: Sleeping for 10 seconds...\n", i+1);
        sleep(5); // Wait for 10 seconds between checks
    }

    printf("Process finished.\n");
    return 0;
}
