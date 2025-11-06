#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define READERS 3
#define WRITERS 2

int read_count = 0, write_count = 0;
pthread_mutex_t rmutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t wmutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t resource = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t readTry = PTHREAD_MUTEX_INITIALIZER;

void* reader(void* arg) {
    int id = *(int*)arg;
    while (1) {
        pthread_mutex_lock(&readTry);
        pthread_mutex_lock(&rmutex);
        read_count++;
        if (read_count == 1)
            pthread_mutex_lock(&resource);
        pthread_mutex_unlock(&rmutex);
        pthread_mutex_unlock(&readTry);

        printf("Reader %d is reading\n", id);
        sleep(1);

        pthread_mutex_lock(&rmutex);
        read_count--;
        if (read_count == 0)
            pthread_mutex_unlock(&resource);
        pthread_mutex_unlock(&rmutex);

        sleep(1);
    }
    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;
    while (1) {
        pthread_mutex_lock(&wmutex);
        write_count++;
        if (write_count == 1)
            pthread_mutex_lock(&readTry);
        pthread_mutex_unlock(&wmutex);

        pthread_mutex_lock(&resource);
        printf("Writer %d is writing\n", id);
        sleep(1);
        pthread_mutex_unlock(&resource);

        pthread_mutex_lock(&wmutex);
        write_count--;
        if (write_count == 0)
            pthread_mutex_unlock(&readTry);
        pthread_mutex_unlock(&wmutex);

        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t rtid[READERS], wtid[WRITERS];
    int r_id[READERS], w_id[WRITERS];

    for (int i = 0; i < READERS; i++) {
        r_id[i] = i + 1;
        pthread_create(&rtid[i], NULL, reader, &r_id[i]);
    }

    for (int i = 0; i < WRITERS; i++) {
        w_id[i] = i + 1;
        pthread_create(&wtid[i], NULL, writer, &w_id[i]);
    }

    for (int i = 0; i < READERS; i++) pthread_join(rtid[i], NULL);
    for (int i = 0; i < WRITERS; i++) pthread_join(wtid[i], NULL);

    return 0;
}
