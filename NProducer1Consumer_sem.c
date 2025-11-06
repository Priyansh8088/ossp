#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <fcntl.h>

#define PRODUCERS 3
#define N 5

void producer(int id, int write_fd, sem_t* sem) {
    for (int i = 0; i < N; i++) {
        sem_wait(sem);
        int num = id * 100 + i;
        write(write_fd, &num, sizeof(num));
        printf("Producer %d: %d\n", id, num);
        sem_post(sem);
        sleep(1);
    }
    exit(0);
}

void consumer(int read_fd) {
    int num;
    while (read(read_fd, &num, sizeof(num)) > 0) {
        printf("Consumer: %d\n", num);
        sleep(1);
    }
}

int main() {
    int fd[2];
    pipe(fd);

    sem_t* sem = sem_open("/pipe_sem", O_CREAT, 0644, 1);

    for (int i = 0; i < PRODUCERS; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            close(fd[0]);
            producer(i + 1, fd[1], sem);
        }
    }

    pid_t cpid = fork();
    if (cpid == 0) {
        close(fd[1]);
        consumer(fd[0]);
        exit(0);
    }

    close(fd[0]);
    close(fd[1]);

    for (int i = 0; i < PRODUCERS; i++) wait(NULL);
    close(fd[1]);
    kill(cpid, SIGTERM);
    wait(NULL);

    sem_close(sem);
    sem_unlink("/pipe_sem");

    return 0;
}
