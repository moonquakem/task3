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

    char input[SHM_SIZE];
    printf("[Sender] Enter message to send: ");
    fgets(input, SHM_SIZE, stdin);
    input[strcspn(input, "\n")] = 0;

    strcpy(shm_ptr, input);
    printf("[Sender] Message sent. Waiting for receiver...\n");
    sem_post(sem_recv); // Signal receiver that data is ready

    sem_wait(sem_send); // Wait for receiver's "over"
    printf("[Sender] Received from receiver: %s\n", shm_ptr);

    shmdt(shm_ptr);
    shmctl(shmid, IPC_RMID, NULL);
    sem_close(sem_send);
    sem_close(sem_recv);
    sem_unlink(SEM_SENDER);
    sem_unlink(SEM_RECEIVER);

    return 0;
}
