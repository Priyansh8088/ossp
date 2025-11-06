#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

void processA(int write_fd, int read_fd) {
    char msg[100], buffer[100];
    for (int i = 0; i < 5; i++) {
        sprintf(msg, "Message %d from A", i + 1);
        write(write_fd, msg, strlen(msg) + 1);
        printf("A sent: %s\n", msg);
        read(read_fd, buffer, sizeof(buffer));
        printf("A received: %s\n", buffer);
        sleep(1);
    }
    close(write_fd);
    close(read_fd);
}

void processB(int write_fd, int read_fd) {
    char msg[100], buffer[100];
    for (int i = 0; i < 5; i++) {
        read(read_fd, buffer, sizeof(buffer));
        printf("B received: %s\n", buffer);
        sprintf(msg, "Reply %d from B", i + 1);
        write(write_fd, msg, strlen(msg) + 1);
        printf("B sent: %s\n", msg);
        sleep(1);
    }
    close(write_fd);
    close(read_fd);
}

int main() {
    int pipeAB[2], pipeBA[2];
    pipe(pipeAB);
    pipe(pipeBA);

    pid_t pid = fork();
    if (pid == 0) {
        close(pipeAB[1]);
        close(pipeBA[0]);
        processB(pipeBA[1], pipeAB[0]);
        exit(0);
    } else {
        close(pipeAB[0]);
        close(pipeBA[1]);
        processA(pipeAB[1], pipeBA[0]);
        wait(NULL);
    }
    return 0;
}
