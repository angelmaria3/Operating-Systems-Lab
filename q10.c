#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define R 5   // number of readers
#define W 3   // number of writers

int readcount = 0;

sem_t mutex;     // protects readcount
sem_t wrt;       // controls access to shared resource
sem_t rqueue;    // queue to give writers priority

void* reader(void* arg) {
    int id = *(int*)arg;

    while (1) {
        sleep(rand() % 3 + 1);

        // Entry section
        sem_wait(&rqueue);
        sem_wait(&mutex);
        readcount++;
        if (readcount == 1) {
            sem_wait(&wrt);   // first reader blocks writers
        }
        sem_post(&mutex);
        sem_post(&rqueue);

        // Critical section (reading)
        printf("Reader %d is reading\n", id);
        sleep(2);
        printf("Reader %d finished reading\n", id);

        // Exit section
        sem_wait(&mutex);
        readcount--;
        if (readcount == 0) {
            sem_post(&wrt);   // last reader releases writer
        }
        sem_post(&mutex);
    }

    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;

    while (1) {
        sleep(rand() % 5 + 2);

        // Entry section
        sem_wait(&rqueue);
        sem_wait(&wrt);

        // Critical section (writing)
        printf("Writer %d is writing\n", id);
        sleep(3);
        printf("Writer %d finished writing\n", id);

        // Exit section
        sem_post(&wrt);
        sem_post(&rqueue);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t rtid[R], wtid[W];
    int rid[R], wid[W];

    // Initialize semaphores
    sem_init(&mutex, 0, 1);
    sem_init(&wrt, 0, 1);
    sem_init(&rqueue, 0, 1);

    // Create reader threads
    for (int i = 0; i < R; i++) {
        rid[i] = i + 1;
        pthread_create(&rtid[i], NULL, reader, &rid[i]);
    }

    // Create writer threads
    for (int i = 0; i < W; i++) {
        wid[i] = i + 1;
        pthread_create(&wtid[i], NULL, writer, &wid[i]);
    }

    // Join threads (program runs indefinitely)
    for (int i = 0; i < R; i++) {
        pthread_join(rtid[i], NULL);
    }

    for (int i = 0; i < W; i++) {
        pthread_join(wtid[i], NULL);
    }

    // Destroy semaphores (never reached in this infinite loop demo)
    sem_destroy(&mutex);
    sem_destroy(&wrt);
    sem_destroy(&rqueue);

    return 0;
}
