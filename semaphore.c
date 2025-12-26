#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <sys/wait.h>
#include <errno.h>

#define NUM_PROCESSES 5
#define MAX_NUMBER 100

// Define union semun if not already defined
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
    struct seminfo *__buf;
};

// Perform semaphore operation
void semaphore_op(int semid, int sem_num, int sem_op) {
    struct sembuf sop;
    sop.sem_num = sem_num;
    sop.sem_op = sem_op;
    sop.sem_flg = 0;
    if (semop(semid, &sop, 1) == -1) {
        perror("semop");
        exit(1);
    }
}

int main() {
    // Create an array of semaphores (5 semaphores)
    int semid = semget(IPC_PRIVATE, NUM_PROCESSES, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget");
        exit(1);
    }

    // Initialize semaphores to 4,3,2,1,0 (each for its turn)
    for (int i = 0; i < NUM_PROCESSES; ++i) {
        union semun arg;
        arg.val = NUM_PROCESSES - 1 - i;
        if (semctl(semid, i, SETVAL, arg) == -1) {
            perror("semctl");
            exit(1);
        }
    }

    // Create processes using fork
    for (int i = 0; i < NUM_PROCESSES; ++i) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            exit(1);
        }

        if (pid == 0) {
            // Child process code
            int my_index = i;

            for (int num = my_index + 1; num <= MAX_NUMBER; num += NUM_PROCESSES) {
                // Wait for my turn (wait - decrease by 4)
                semaphore_op(semid, my_index, -4);

                // Print
                printf("Process %d: %d\n", my_index + 1, num);
                fflush(stdout);

                // Delay of one second after print
                sleep(1);

                // Signal the other 4 semaphores (increase by 1)
                for (int j = 0; j < NUM_PROCESSES; ++j) {
                    if (j != my_index) {
                        semaphore_op(semid, j, 1);
                    }
                }
            }

            // Exit child process
            exit(0);
        }
    }

    // Wait for all child processes to finish
    for (int i = 0; i < NUM_PROCESSES; ++i) {
        wait(NULL);
    }

    // Remove the semaphores
    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("semctl IPC_RMID");
        exit(1);
    }

    return 0;
}