#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define FIFO1 "fifo1"
#define FIFO2 "fifo2"

int main() {
    int num, result;
    pid_t pid = getpid();

    printf("Process B started (PID = %d)\n", pid);

    mkfifo(FIFO1, 0666);
    mkfifo(FIFO2, 0666);

    int fd1 = open(FIFO1, O_RDONLY);
    read(fd1, &num, sizeof(num));
    close(fd1);
    printf("[B] Received %d from Process A\n", num);

    result = num * num;
    printf("[B] Processed result = %d\n", result);

    int fd2 = open(FIFO2, O_WRONLY);
    write(fd2, &result, sizeof(result));
    close(fd2);

    printf("[B] Sent result back to A. PID: %d\n", pid);
    return 0;
}
