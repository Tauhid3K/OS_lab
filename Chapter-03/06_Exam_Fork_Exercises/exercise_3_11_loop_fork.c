#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Exercise 3.11 (Fig. 3.32): 4 forks in a loop create 2^4 = 16 total processes

int main(void)
{
    printf("--- Exercise 3.11 (Figure 3.32) Execution ---\n");
    printf("Original parent PID: %d\n\n", getpid());

    int i;
    for (i = 0; i < 4; i++) {
        fork();
    }

    printf("Process alive: PID %d, Parent PID %d\n", getpid(), getppid());

    // Clean up child processes
    while (wait(NULL) > 0);

    return 0;
}
