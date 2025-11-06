#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5

sem_t forks[N];

void* philosopher_naive(void* arg) {
    int id = *(int*)arg;
    while (1) {
        printf("Philosopher %d is thinking\n", id);
        sleep(1);
        sem_wait(&forks[id]);
        sem_wait(&forks[(id + 1) % N]);
        printf("Philosopher %d is eating\n", id);
        sleep(1);
        sem_post(&forks[id]);
        sem_post(&forks[(id + 1) % N]);
    }
    return NULL;
}

void* philosopher_ordered(void* arg) {
    int id = *(int*)arg;
    int first = id < (id + 1) % N ? id : (id + 1) % N;
    int second = id < (id + 1) % N ? (id + 1) % N : id;

    while (1) {
        printf("Philosopher %d is thinking\n", id);
        sleep(1);
        sem_wait(&forks[first]);
        sem_wait(&forks[second]);
        printf("Philosopher %d is eating\n", id);
        sleep(1);
        sem_post(&forks[first]);
        sem_post(&forks[second]);
    }
    return NULL;
}

int main() {
    pthread_t tid[N];
    int id[N];

    for (int i = 0; i < N; i++)
        sem_init(&forks[i], 0, 1);

    printf("=== Naive Locking (Deadlock Likely) ===\n");
    for (int i = 0; i < N; i++) {
        id[i] = i;
        pthread_create(&tid[i], NULL, philosopher_naive, &id[i]);
    }
    sleep(10);

    printf("\n=== Ordered Locking (No Deadlock) ===\n");
    for (int i = 0; i < N; i++)
        pthread_cancel(tid[i]);

    for (int i = 0; i < N; i++)
        pthread_create(&tid[i], NULL, philosopher_ordered, &id[i]);

    for (int i = 0; i < N; i++)
        pthread_join(tid[i], NULL);

    for (int i = 0; i < N; i++)
        sem_destroy(&forks[i]);

    return 0;
}
