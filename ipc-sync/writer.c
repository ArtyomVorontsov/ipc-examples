#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <semaphore.h>

#define THREAD_COUNT 3
#define FILE_NAME "shared.txt"

sem_t *sem;

void* write_to_file(void* arg) {
    int thread_id = *(int*)arg;
    pid_t pid = getpid();

    for (int i = 0; i < 5; i++) {
        sem_wait(sem);
        FILE* f = fopen(FILE_NAME, "a");
        if (f) {
            fprintf(f, "Process %d Thread %d writing line %d\n", pid, thread_id, i+1);
            fclose(f);
        }
        printf("[Writer] PID=%d TID=%d wrote line %d\n", pid, thread_id, i+1);
        sem_post(sem);
        sleep(1);
    }
    return NULL;
}

int main() {
    sem = sem_open("/sync_sem", O_CREAT, 0644, 1);
    pthread_t threads[THREAD_COUNT];
    int ids[THREAD_COUNT];

    for (int i = 0; i < THREAD_COUNT; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, write_to_file, &ids[i]);
    }
    for (int i = 0; i < THREAD_COUNT; i++) pthread_join(threads[i], NULL);

    sem_close(sem);
    return 0;
}

