#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024

int main() {
    char input[MAX_CMD_LEN];
    while (1) {
        printf("my_shell> ");
        if (fgets(input, MAX_CMD_LEN, stdin) == NULL) break;
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        if (strcmp(input, "exit") == 0) {
            printf("Exiting my_shell...\n");
            break;
        }

        if (strcmp(input, "cmd1") == 0 || strcmp(input, "cmd2") == 0 || strcmp(input, "cmd3") == 0) {
            pid_t pid = fork();
            if (pid < 0) {
                perror("fork failed");
            } else if (pid == 0) {
                // Child process
                char path[1024];
                // Try local directory first
                snprintf(path, sizeof(path), "./%s", input);
                execl(path, input, NULL);
                
                // If failed, try exp1/ subdirectory (in case run from root)
                snprintf(path, sizeof(path), "./exp1/%s", input);
                execl(path, input, NULL);

                perror("exec failed");
                exit(1);
            } else {
                // Parent process
                wait(NULL);
            }
        } else if (strlen(input) > 0) {
            printf("Command not found: %s\n", input);
        }
    }
    return 0;
}
