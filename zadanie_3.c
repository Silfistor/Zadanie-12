#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_LEN 256

void execute_with_pipe(char* args1[], char* args2[]) {
    int pipefd[2];
    pid_t p1, p2;

    if (pipe(pipefd) == -1) {
        perror("pipe");
        return;
    }

    p1 = fork();
    if (p1 == 0) {
        // Первый процесс пишет
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);
        execvp(args1[0], args1);
        exit(1);
    }

    p2 = fork();
    if (p2 == 0) {
        // Второй процесс читает 
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);
        execvp(args2[0], args2);
        exit(1);
    }

    // Родитель
    close(pipefd[0]);
    close(pipefd[1]);
    waitpid(p1, NULL, 0);
    waitpid(p2, NULL, 0);
}

int main() {
    char input[MAX_LEN];
    char* args1[MAX_ARGS];
    char* args2[MAX_ARGS];

    printf("=== Shell с поддержкой | (exit для выхода) ===\n");

    while (1) {
        printf("> ");
        fflush(stdout);
        fgets(input, MAX_LEN, stdin);

        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) break;
        char* pipe_pos = strstr(input, " | ");
        if (!pipe_pos) {
            int i = 0;
            char* token = strtok(input, " ");
            while (token && i < MAX_ARGS - 1) {
                args1[i++] = token;
                token = strtok(NULL, " ");
            }
            args1[i] = NULL;

            if (i == 0) continue;

            pid_t pid = fork();
            if (pid == 0) {
                execvp(args1[0], args1);
                printf("Команда не найдена: %s\n", args1[0]);
                exit(1);
            } else {
                wait(NULL);
            }
        } else {
            *pipe_pos = 0;
            char* cmd1 = input;
            char* cmd2 = pipe_pos + 3;
            int i = 0;
            char* token = strtok(cmd1, " ");
            while (token && i < MAX_ARGS - 1) {
                args1[i++] = token;
                token = strtok(NULL, " ");
            }
            args1[i] = NULL;
            i = 0;
            token = strtok(cmd2, " ");
            while (token && i < MAX_ARGS - 1) {
                args2[i++] = token;
                token = strtok(NULL, " ");
            }
            args2[i] = NULL;

            execute_with_pipe(args1, args2);
        }
    }

    printf("Выход.\n");
    return 0;
}
