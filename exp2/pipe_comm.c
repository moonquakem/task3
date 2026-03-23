#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <fcntl.h>
#include <errno.h>

#define SEM_NAME "/pipe_mutex"
#define MSG_SIZE 64

int main() {
    int fd[2];
    sem_t *mutex;

    // Create pipe
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    // Create/open semaphore
    sem_unlink(SEM_NAME);
    mutex = sem_open(SEM_NAME, O_CREAT, 0644, 1);
    if (mutex == SEM_FAILED) {
        perror("sem_open");
        exit(1);
    }

    for (int i = 0; i < 3; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            // Child process
            close(fd[0]); // Close read end

            sem_wait(mutex);
            char buf[MSG_SIZE];
            sprintf(buf, "Message from child %d (PID: %d)", i + 1, getpid());
            printf("Child %d is writing to pipe...\n", i + 1);
            write(fd[1], buf, MSG_SIZE);
            sleep(1); // Simulate some work
            sem_post(mutex);

            close(fd[1]);
            exit(0);
        } else if (pid < 0) {
            perror("fork");
            exit(1);
        }
    }

    // Parent process
    close(fd[1]); // Close write end

    // Wait for all children to finish sending
    for (int i = 0; i < 3; i++) {
        wait(NULL);
    }

    printf("\nParent receiving messages:\n");
    char read_buf[MSG_SIZE];
    while (read(fd[0], read_buf, MSG_SIZE) > 0) {
        printf("Received: %s\n", read_buf);
    }

    close(fd[0]);
    sem_close(mutex);
    sem_unlink(SEM_NAME);

    // Testing pipe size
    printf("\nTesting pipe default size...\n");
    int test_fd[2];
    pipe(test_fd);
    int flags = fcntl(test_fd[1], F_GETFL);
    fcntl(test_fd[1], F_SETFL, flags | O_NONBLOCK);

    int count = 0;
    char c = 'a';
    while (write(test_fd[1], &c, 1) != -1) {
        count++;
    }
    printf("Pipe default capacity is approximately: %d bytes (%.2f KB)\n", count, count / 1024.0);

    return 0;
}
