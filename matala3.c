#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>

// Define union semun if not already defined
union semun {
    int val;
    struct semid_ds* buf;
    unsigned short* array;
    struct seminfo* __buf;
};

#define NUM_PROCESSES 100

// Perform semaphore down (P) operation
void sem_down(int semid) {
    struct sembuf op = { 0, -1, 0 };
    if (semop(semid, &op, 1) == -1) {
        perror("sem_down failed");
        exit(1);
    }
}

// Perform semaphore up (V) operation
void sem_up(int semid) {
    struct sembuf op = { 0, 1, 0 };
    if (semop(semid, &op, 1) == -1) {
        perror("sem_up failed");
        exit(1);
    }
}

int main() {
    // Create shared memory segment for an integer
    int shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget failed");
        exit(1);
    }

    // Attach to shared memory
    int* sum = (int*)shmat(shmid, NULL, 0);
    if (sum == (void*)-1) {
        perror("shmat failed");
        exit(1);
    }

    *sum = 0;  // Initialize the sum to 0

    // Create a semaphore with one entry
    int semid = semget(IPC_PRIVATE, 1, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget failed");
        exit(1);
    }

    // Initialize the semaphore to 1 using union semun
    union semun arg;
    arg.val = 1;
    if (semctl(semid, 0, SETVAL, arg) == -1) {
        perror("semctl SETVAL failed");
        exit(1);
    }

    // Create 100 child processes
    for (int i = 1; i <= NUM_PROCESSES; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            // Child process
            sem_down(semid);      // Enter critical section

            int before = *sum;
            *sum += i;
            printf("Child %d: added %d, before = %d, after = %d\n", getpid(), i, before, *sum);
            fflush(stdout);       // Flush to avoid output buffering issues

            sem_up(semid);        // Exit critical section
            shmdt(sum);           // Detach from shared memory
            exit(0);
        }
        else if (pid < 0) {
            perror("fork failed");
            exit(1);
        }
    }

    // Wait for all child processes to finish
    for (int i = 0; i < NUM_PROCESSES; i++) {
        wait(NULL);
    }

    // Print final result
    printf("Sum from 1 to 100 is: %d\n", *sum);

    // Cleanup shared memory and semaphore
    shmdt(sum);
    shmctl(shmid, IPC_RMID, NULL);
    semctl(semid, 0, IPC_RMID);

    return 0;
}
