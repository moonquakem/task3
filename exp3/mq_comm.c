#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/msg.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_TEXT 512

struct msg_buf {
    long mtype;
    char mtext[MAX_TEXT];
};

int msqid;
sem_t stdin_mutex;
sem_t over1_sem, over2_sem;

void* sender1_func(void* arg) {
    struct msg_buf msg;
    char input[MAX_TEXT];

    while (1) {
        sem_wait(&stdin_mutex);
        printf("[Sender 1] Enter message (exit to quit): ");
        if (fgets(input, MAX_TEXT, stdin) == NULL) {
            sem_post(&stdin_mutex);
            break;
        }
        input[strcspn(input, "\n")] = 0;
        sem_post(&stdin_mutex);

        if (strcmp(input, "exit") == 0) {
            msg.mtype = 1;
            strcpy(msg.mtext, "endl1");
            msgsnd(msqid, &msg, sizeof(msg.mtext), 0);
            break;
        }

        msg.mtype = 1;
        strcpy(msg.mtext, input);
        msgsnd(msqid, &msg, sizeof(msg.mtext), 0);
    }

    printf("[Sender 1] Waiting for receiver answer...\n");
    msgrcv(msqid, &msg, sizeof(msg.mtext), 2, 0); // Type 2 for sender1
    printf("[Sender 1] Received answer: %s\n", msg.mtext);
    
    return NULL;
}

void* sender2_func(void* arg) {
    struct msg_buf msg;
    char input[MAX_TEXT];

    while (1) {
        sem_wait(&stdin_mutex);
        printf("[Sender 2] Enter message (exit to quit): ");
        if (fgets(input, MAX_TEXT, stdin) == NULL) {
            sem_post(&stdin_mutex);
            break;
        }
        input[strcspn(input, "\n")] = 0;
        sem_post(&stdin_mutex);

        if (strcmp(input, "exit") == 0) {
            msg.mtype = 1;
            strcpy(msg.mtext, "endl2");
            msgsnd(msqid, &msg, sizeof(msg.mtext), 0);
            break;
        }

        msg.mtype = 1;
        strcpy(msg.mtext, input);
        msgsnd(msqid, &msg, sizeof(msg.mtext), 0);
    }

    printf("[Sender 2] Waiting for receiver answer...\n");
    msgrcv(msqid, &msg, sizeof(msg.mtext), 3, 0); // Type 3 for sender2
    printf("[Sender 2] Received answer: %s\n", msg.mtext);

    return NULL;
}

void* receiver_func(void* arg) {
    struct msg_buf msg;
    int endl1_received = 0, endl2_received = 0;

    while (!endl1_received || !endl2_received) {
        msgrcv(msqid, &msg, sizeof(msg.mtext), 1, 0); // Type 1 for receiver
        printf("[Receiver] Received: %s\n", msg.mtext);

        if (strcmp(msg.mtext, "endl1") == 0) {
            endl1_received = 1;
            struct msg_buf reply;
            reply.mtype = 2;
            strcpy(reply.mtext, "over1");
            msgsnd(msqid, &reply, sizeof(reply.mtext), 0);
        } else if (strcmp(msg.mtext, "endl2") == 0) {
            endl2_received = 1;
            struct msg_buf reply;
            reply.mtype = 3;
            strcpy(reply.mtext, "over2");
            msgsnd(msqid, &reply, sizeof(reply.mtext), 0);
        }
    }
    
    return NULL;
}

int main() {
    key_t key = ftok(".", 'a');
    msqid = msgget(key, 0666 | IPC_CREAT);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    sem_init(&stdin_mutex, 0, 1);

    pthread_t s1, s2, r;
    pthread_create(&r, NULL, receiver_func, NULL);
    pthread_create(&s1, NULL, sender1_func, NULL);
    pthread_create(&s2, NULL, sender2_func, NULL);

    pthread_join(s1, NULL);
    pthread_join(s2, NULL);
    pthread_join(r, NULL);

    msgctl(msqid, IPC_RMID, NULL);
    sem_destroy(&stdin_mutex);

    printf("All threads finished. Message queue deleted.\n");
    return 0;
}
