#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void producer(int write_fd) {
    int num = 1;
    for (int i = 0; i < 5; i++) {
        write(write_fd, &num, sizeof(num));
        printf("Producer: %d\n", num);
        num++;
        sleep(1);
    }
    close(write_fd);
}

void processor(int read_fd, int write_fd) {
    int num;
    while (read(read_fd, &num, sizeof(num)) > 0) {
        num *= 2;
        write(write_fd, &num, sizeof(num));
        printf("Processor: %d\n", num);
        sleep(1);
    }
    close(read_fd);
    close(write_fd);
}

void consumer(int read_fd) {
    int num;
    while (read(read_fd, &num, sizeof(num)) > 0) {
        printf("Consumer: %d\n", num);
        sleep(1);
    }
    close(read_fd);
}

int main() {
    int pipe1[2], pipe2[2];
    pipe(pipe1);
    pipe(pipe2);

    pid_t pid1 = fork();
    if (pid1 == 0) {
        close(pipe1[0]);
        close(pipe2[0]);
        close(pipe2[1]);
        producer(pipe1[1]);
        exit(0);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        close(pipe1[1]);
        close(pipe2[0]);
        processor(pipe1[0], pipe2[1]);
        exit(0);
    }

    pid_t pid3 = fork();
    if (pid3 == 0) {
        close(pipe1[0]);
        close(pipe1[1]);
        close(pipe2[1]);
        consumer(pipe2[0]);
        exit(0);
    }

    close(pipe1[0]);
    close(pipe1[1]);
    close(pipe2[0]);
    close(pipe2[1]);

    wait(NULL);
    wait(NULL);
    wait(NULL);

    return 0;
}
