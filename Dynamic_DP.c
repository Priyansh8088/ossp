#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_PHILOSOPHERS 10

sem_t forks[MAX_PHILOSOPHERS];
sem_t table_lock;
int active_philosophers = 0;

typedef struct {
    int id;
    int left;
    int right;
    int active;
    pthread_t thread;
} Philosopher;

Philosopher philosophers[MAX_PHILOSOPHERS];

void* philosopher_life(void* arg) {
    Philosopher* p = (Philosopher*)arg;
    while (p->active) {
        printf("Philosopher %d is thinking\n", p->id);
        sleep(rand() % 2 + 1);

        sem_wait(&table_lock);
        sem_wait(&forks[p->left]);
        sem_wait(&forks[p->right]);
        sem_post(&table_lock);

        printf("Philosopher %d is eating\n", p->id);
        sleep(rand() % 2 + 1);

        sem_post(&forks[p->left]);
        sem_post(&forks[p->right]);

        printf("Philosopher %d finished eating\n", p->id);
        sleep(rand() % 2 + 1);
    }

    printf("Philosopher %d has left the table\n", p->id);
    return NULL;
}

void add_philosopher(int id) {
    if (active_philosophers >= MAX_PHILOSOPHERS) return;

    philosophers[id].id = id;
    philosophers[id].left = id;
    philosophers[id].right = (id + 1) % MAX_PHILOSOPHERS;
    philosophers[id].active = 1;

    sem_init(&forks[id], 0, 1);
    pthread_create(&philosophers[id].thread, NULL, philosopher_life, &philosophers[id]);

    active_philosophers++;
    printf("Philosopher %d joined the table\n", id);
}

void remove_philosopher(int id) {
    philosophers[id].active = 0;
    pthread_join(philosophers[id].thread, NULL);
    sem_destroy(&forks[id]);
    active_philosophers--;
}

int main() {
    sem_init(&table_lock, 0, 1);

    add_philosopher(0);
    add_philosopher(1);
    add_philosopher(2);
    sleep(5);

    add_philosopher(3);
    sleep(5);

    remove_philosopher(1);
    sleep(5);

    add_philosopher(4);
    sleep(5);

    for (int i = 0; i < MAX_PHILOSOPHERS; i++) {
        if (philosophers[i].active)
            remove_philosopher(i);
    }

    sem_destroy(&table_lock);
    return 0;
}
