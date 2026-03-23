#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Listing current directory files:\n");
    execlp("ls", "ls", "-l", NULL);
    return 0;
}
