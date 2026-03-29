#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>

pid_t pids[4];

void handler(int sig) {
    printf("\n[SYSTEM] Signal received: %d\n", sig);

    if (sig == SIGINT) {
        for (int i = 0; i < 4; i++) {
            if (pids[i] > 0)
                kill(pids[i], SIGTERM);
        }
        while (wait(NULL) > 0);
        printf("[SYSTEM] Clean shutdown\n");
        exit(0);
    }
}

int main() {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handler;

    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGUSR1, &sa, NULL);

    int pipefd[2];
    pipe(pipefd);

    mkfifo("alert_fifo", 0666);

    if ((pids[0] = fork()) == 0) {
        dup2(pipefd[1], STDOUT_FILENO);
        execl("./sensor", "sensor", NULL);
    }

    if ((pids[1] = fork()) == 0) {
        dup2(pipefd[0], STDIN_FILENO);
        execl("./processor", "processor", NULL);
    }

    if ((pids[2] = fork()) == 0) {
        execl("./logger", "logger", NULL);
    }

    if ((pids[3] = fork()) == 0) {
        execl("./alert", "alert", NULL);
    }

    for (int i = 0; i < 4; i++)
        waitpid(pids[i], NULL, 0);

    return 0;
}
