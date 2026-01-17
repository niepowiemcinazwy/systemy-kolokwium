#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

struct Packet {
    pid_t pid;
    int value;
};

int main(int argc, char *argv[]) {
    int N;
    if (argc == 2) {
        N = atoi(argv[1]);
    } else {
        N = 5;
    }

    mkfifo("kolektor.fifo", 0666);

    for (int i = 0; i < N; i++) {
        if (fork() == 0) {
            srand(time(NULL) ^ getpid());
            int fd = open("kolektor.fifo", O_WRONLY);
            struct Packet pkg;
            pkg.pid = getpid();
            pkg.value = rand() % 100;
            write(fd, &pkg, sizeof(pkg));
            close(fd);
            exit(0);
        }
    }

    int fd = open("kolektor.fifo", O_RDONLY);
    struct Packet pkg;
    int sum = 0;
    int count = 0;

    while (count < N) {
        if (read(fd, &pkg, sizeof(pkg)) > 0) {
            sum += pkg.value;
            count++;
        }
    }

    printf("Suma odebrana od %d dzieci: %d\n", N, sum);

    close(fd);
    unlink("kolektor.fifo");
    return 0;
}