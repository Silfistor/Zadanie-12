#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>

#define FIFO_NAME "/tmp/my_fifo"
#define MESSAGE "Hi!"

int main() {
    mkfifo(FIFO_NAME, 0666); 

    int fd = open(FIFO_NAME, O_WRONLY); // только на запись
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    write(fd, MESSAGE, strlen(MESSAGE));
    printf("[SERVER] Отправлено: %s\n", MESSAGE);

    close(fd);
    return 0;
}



