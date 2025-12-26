#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>


#define FILE_NAME "child_message.txt"
#define CONTENT "Hello Dad, I wrote to the file successfully!\n"

// Function called when the parent receives the signal from the child
void handle_sigusr1(int sig) {
    printf("Parent received a signal from the child!\n");

    FILE* file = fopen(FILE_NAME, "r");
    if (!file) {
        perror("Error opening file for reading");
        exit(1);
    }

    char buffer[256];
    printf("File content:\n");
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%s", buffer);
    }

    fclose(file);
    exit(0);  // End the parent process after reading the file
}

int main() {
    int pid;

    signal(SIGUSR1, handle_sigusr1);  // Parent listens for a signal from the child

    pid = fork();  // Create a child process

    if (pid < 0) {
        perror("Error creating process");
        exit(1);
    }

    if (pid == 0) {
        // This code belongs to the child process
        FILE* file = fopen(FILE_NAME, "w");
        if (!file) {
            perror("Error opening file for writing");
            exit(1);
        }

        fputs(CONTENT, file);  // Write to the file
        fclose(file);

        printf("Child wrote to the file.\n");

        kill(getppid(), SIGUSR1);  // Send signal to the parent

        exit(0);  // End the child process
    }
    else {
        // This code belongs to the parent process
        printf("Parent is waiting for a signal from the child...\n");

        while (1) {
            pause();  // Wait for signal
        }
    }

    return 0;
}