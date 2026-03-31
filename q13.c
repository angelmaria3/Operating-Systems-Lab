#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdlib.h>
#include <time.h>

#define N 5   // Number of philosophers

sem_t forks[N];   // One semaphore per fork
sem_t room;      // Limits philosophers entering critical section

void* philosopher(void* arg) {
    int i = *(int*)arg;

    while (1) {
        printf("Philosopher %d is thinking\n", i);
        sleep(rand() % 3 + 1);

        // Deadlock-free entry: limit number of philosophers who can try to eat
        sem_wait(&room);

        // Pick up forks
        sem_wait(&forks[i]);                 // left fork
        sem_wait(&forks[(i + 1) % N]);       // right fork

        printf("Philosopher %d is eating\n", i);
        sleep(2);
        printf("Philosopher %d finished eating\n", i);

        // Put down forks
        sem_post(&forks[i]);
        sem_post(&forks[(i + 1) % N]);

        sem_post(&room);   // leave the room

        sleep(rand() % 3 + 1);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t p[N];
    int id[N];

    // Initialize semaphores
    sem_init(&room, 0, N - 1);   // Allow at most N-1 philosophers to try eating
    for (int i = 0; i < N; i++) {
        sem_init(&forks[i], 0, 1);   // Each fork is available
    }

    // Create philosopher threads
    for (int i = 0; i < N; i++) {
        id[i] = i;
        pthread_create(&p[i], NULL, philosopher, &id[i]);
    }

    // Join threads (runs forever; Ctrl+C to stop)
    for (int i = 0; i < N; i++) {
        pthread_join(p[i], NULL);
    }

    // Cleanup (not reached due to infinite loop)
    sem_destroy(&room);
    for (int i = 0; i < N; i++) {
        sem_destroy(&forks[i]);
    }

    return 0;
}
