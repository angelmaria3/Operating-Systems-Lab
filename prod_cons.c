#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdlib.h>
#include <time.h>

#define N 5   // Buffer size

sem_t full, empty, mutex;
int buffer[N];
int in = 0, out = 0;

void* producer(void* arg) {
    while (1) {
        int item = rand() % 100;     // produce item
        sleep(rand() % 3 + 1);

        sem_wait(&empty);           // wait for empty slot
        sem_wait(&mutex);           // enter critical section

        buffer[in] = item;
        printf("Produced item %d\n", item);
        in = (in + 1) % N;

        sem_post(&mutex);           // leave critical section
        sem_post(&full);            // signal item available
    }
    return NULL;
}

void* consumer(void* arg) {
    while (1) {
        sleep(rand() % 4 + 1);

        sem_wait(&full);            // wait for available item
        sem_wait(&mutex);           // enter critical section

        int item = buffer[out];
        printf("Consumed item %d\n", item);
        out = (out + 1) % N;

        sem_post(&mutex);           // leave critical section
        sem_post(&empty);           // signal empty slot
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t p, c;

    sem_init(&full, 0, 0);          // initially, buffer is empty
    sem_init(&empty, 0, N);         // N empty slots
    sem_init(&mutex, 0, 1);         // binary semaphore for mutual exclusion

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    sem_destroy(&full);
    sem_destroy(&empty);
    sem_destroy(&mutex);

    return 0;
}
