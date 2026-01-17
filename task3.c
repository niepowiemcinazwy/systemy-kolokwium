#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main() {
    mkfifo("fifo_A", 0666);
    mkfifo("fifo_B", 0666);

    if (fork() == 0) {
        int fd_a = open("fifo_A", O_RDONLY);
        char buffer[10];
        read(fd_a, buffer, sizeof(buffer));
        printf("Dziecko odebralo: %s\n", buffer);
        close(fd_a);

        int fd_b = open("fifo_B", O_WRONLY);
        write(fd_b, "PONG", 5);
        close(fd_b);
        exit(0);
    } else {
        int fd_a = open("fifo_A", O_WRONLY);
        write(fd_a, "PING", 5);
        close(fd_a);

        int fd_b = open("fifo_B", O_RDONLY);
        char buffer[10];
        read(fd_b, buffer, sizeof(buffer));
        printf("Rodzic odebral: %s\n", buffer);
        close(fd_b);
    }

    unlink("fifo_A");
    unlink("fifo_B");
    return 0;
}