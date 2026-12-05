#include <stdio.h>

#ifdef _WIN32
#include <windows.h>

#define BUFFER_SIZE 25

// Fig. 3.25: Windows anonymous pipe (child process)
int main(void)
{
    HANDLE hStdIn;
    char buffer[BUFFER_SIZE];
    DWORD bytesRead;

    // Get the standard input handle (redirected by parent to pipe read end)
    hStdIn = GetStdHandle(STD_INPUT_HANDLE);

    // Read from the anonymous pipe
    if (ReadFile(hStdIn, buffer, BUFFER_SIZE, &bytesRead, NULL)) {
        printf("Child Process: Read from pipe: %s\n", buffer);
    }
    else {
        fprintf(stderr, "Child Process: ReadFile failed.\n");
        return 1;
    }

    return 0;
}
#else
int main(void)
{
    printf("Windows anonymous pipe (child): compile and run on Windows.\n");
    return 0;
}
#endif
