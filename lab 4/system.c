#include <stdio.h>
#include <unistd.h> // for fork(), getpid(), getppid()
#include <sys/types.h> // for pid_t

int main() {

    printf("Biddhyasaud-MacBook-Pro OS cd /Users/OS/lab 4/Q.2\n");
    pid_t pid;

    // Create a new process
    pid = fork();

    if (pid < 0) {
        // fork() returns a negative value if process creation fails
        printf("Process creation failed!\n");
    }
    else if (pid == 0) {
        // fork() returns 0 in the child process
        printf("Child Process:\n");
        printf("PID: %d, Parent PID: %d\n", getpid(), getppid());
    }
    else {
        // fork() returns the child's PID in the parent process
        printf("Parent Process:\n");
        printf("PID: %d, Child PID: %d\n", getpid(), pid);
    }

    return 0;
}
