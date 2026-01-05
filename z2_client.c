#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>

#define FIFO_NAME "/tmp/my_fifo"

int main() {
    int fd = open(FIFO_NAME, O_RDONLY); // только на чтение
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    char buf[256];
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    if (n > 0) {
        buf[n] = '\0';
        printf("[CLIENT] Получено: %s\n", buf);
    }

    close(fd);
    unlink(FIFO_NAME); // удаляем 
    return 0;
}
