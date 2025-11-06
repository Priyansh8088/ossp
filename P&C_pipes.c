#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void producer(int write_fd) {
    int num = 0;
    while (1) {
        write(write_fd, &num, sizeof(num));
        printf("Produced: %d\n", num);
        num++;
        sleep(1);
    }
}

void consumer(int read_fd) {
    int num;
    while (read(read_fd, &num, sizeof(num)) > 0) {
        printf("Consumed: %d\n", num);
        sleep(1);
    }
}

int main() {
    int fd[2];
    pid_t pid;
    pipe(fd);
    pid = fork();

    if (pid == 0) {
        close(fd[1]);
        consumer(fd[0]);
        close(fd[0]);
    } else {
        close(fd[0]);
        producer(fd[1]);
        close(fd[1]);
    }
    return 0;
}
