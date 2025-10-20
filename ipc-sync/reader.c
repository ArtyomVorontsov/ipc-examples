#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <semaphore.h>

#define THREAD_COUNT 2
#define FILE_NAME "shared.txt"

sem_t *sem;

void* read_file(void* arg) {
    int thread_id = *(int*)arg;
    pid_t pid = getpid();

    for (int i = 0; i < 5; i++) {
        sem_wait(sem);
        FILE* f = fopen(FILE_NAME, "r");
        if (f) {
            printf("[Reader] PID=%d TID=%d reading file:\n", pid, thread_id);
            char line[256];
            while (fgets(line, sizeof(line), f)) printf("  %s", line);
            fclose(f);
        }
        sem_post(sem);
        sleep(2);
    }
    return NULL;
}

int main() {
    sem = sem_open("/sync_sem", 0);
    pthread_t threads[THREAD_COUNT];
    int ids[THREAD_COUNT];

    for (int i = 0; i < THREAD_COUNT; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, read_file, &ids[i]);
    }
    for (int i = 0; i < THREAD_COUNT; i++) pthread_join(threads[i], NULL);

    sem_close(sem);
    return 0;
}

