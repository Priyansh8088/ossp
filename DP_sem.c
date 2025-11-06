#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5

sem_t forks[N];
sem_t waiter;

void* philosopher(void* arg) {
    int id = *(int*)arg;
    while (1) {
        printf("Philosopher %d is thinking\n", id);
        sleep(1);

        sem_wait(&waiter);
        sem_wait(&forks[id]);
        sem_wait(&forks[(id + 1) % N]);

        printf("Philosopher %d is eating\n", id);
        sleep(1);

        sem_post(&forks[id]);
        sem_post(&forks[(id + 1) % N]);
        sem_post(&waiter);
    }
    return NULL;
}

int main() {
    pthread_t tid[N];
    int id[N];

    sem_init(&waiter, 0, N - 1);
    for (int i = 0; i < N; i++)
        sem_init(&forks[i], 0, 1);

    for (int i = 0; i < N; i++) {
        id[i] = i;
        pthread_create(&tid[i], NULL, philosopher, &id[i]);
    }

    for (int i = 0; i < N; i++)
        pthread_join(tid[i], NULL);

    sem_destroy(&waiter);
    for (int i = 0; i < N; i++)
        sem_destroy(&forks[i]);

    return 0;
}
