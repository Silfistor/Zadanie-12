#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int pipefd[2];
    pid_t pid;
    char msg[] = "Hi!";
    char buf[256];

    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(1);
    }

    pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        // Дочерний: читает
        close(pipefd[1]); // закрываем запись

        ssize_t n = read(pipefd[0], buf, sizeof(buf) - 1);
        if (n > 0) {
            buf[n] = '\0';
            printf("[CHILD] Получено: %s\n", buf);
        }
        close(pipefd[0]);

    } else {
        // Родитель: пишет
        close(pipefd[0]); // закрываем чтение

        write(pipefd[1], msg, strlen(msg));
        printf("[PARENT] Отправил: %s\n", msg);
        close(pipefd[1]);

        wait(NULL);
        printf("[PARENT] Дочерний завершился.\n");
    }

    return 0;
}

