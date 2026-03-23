#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <semaphore.h>
#include <fcntl.h>
#include <unistd.h>

#define SHM_SIZE 1024
#define SEM_SENDER "/sem_shm_sender"
#define SEM_RECEIVER "/sem_shm_receiver"

int main() {
    key_t key = ftok(".", 's');
    int shmid = shmget(key, SHM_SIZE, 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    char *shm_ptr = (char *)shmat(shmid, NULL, 0);
    if (shm_ptr == (void *)-1) {
        perror("shmat");
        exit(1);
    }

    sem_t *sem_send = sem_open(SEM_SENDER, O_CREAT, 0666, 0);
    sem_t *sem_recv = sem_open(SEM_RECEIVER, O_CREAT, 0666, 0);

    printf("[Receiver] Waiting for message...\n");
    sem_wait(sem_recv); // Wait for sender to put data

    printf("[Receiver] Received: %s\n", shm_ptr);

    printf("[Receiver] Sending 'over' to sender...\n");
    strcpy(shm_ptr, "over");
    sem_post(sem_send); // Signal sender that "over" is ready

    shmdt(shm_ptr);
    sem_close(sem_send);
    sem_close(sem_recv);

    return 0;
}
