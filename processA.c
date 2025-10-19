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

    printf("Process A started (PID = %d)\n", pid);

    // Create FIFOs if not exist
    mkfifo(FIFO1, 0666);
    mkfifo(FIFO2, 0666);

    printf("[A] Enter number to send: ");
    scanf("%d", &num);

    int fd1 = open(FIFO1, O_WRONLY);
    write(fd1, &num, sizeof(num));
    close(fd1);
    printf("[A] Sent %d to Process B\n", num);

    int fd2 = open(FIFO2, O_RDONLY);
    read(fd2, &result, sizeof(result));
    close(fd2);
    printf("[A] Received result from B: %d\n", result);

    printf("[A] Communication complete. PID: %d\n", pid);
    unlink(FIFO1);
    unlink(FIFO2);
    return 0;
}
