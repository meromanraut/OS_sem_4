#include <stdio.h>
#include <unistd.h> // for fork(), getpid(), getppid()
#include <sys/types.h> // for pid_t

int main() {
    printf("Biddhyasaud-MacBook-Pro OS cd /Users/OS/lab 4/Q.3\n");
    pid_t pid;

    // Create a new process
    pid = fork();

    if (pid < 0) {
        // Error handling
        printf("Fork failed!\n");
        return 1;
    }
    else if (pid == 0) {
        // This block runs in the child process
        printf("Child Process:\n");
        printf("PID: %d, Parent PID: %d\n", getpid(), getppid());
    }
    else {
        // This block runs in the parent process
        printf("Parent Process:\n");
        printf("PID: %d, Child PID: %d\n", getpid(), pid);
        
    }


    return 0;
}
