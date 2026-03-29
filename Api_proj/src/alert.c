#include <stdio.h>
#include <sys/msg.h>
#include <fcntl.h>
#include <unistd.h>
#include "../include/common.h"

int main() {
    int msgid = msgget(MSG_KEY, 0666);
    int fd = open("alert_fifo", O_RDONLY);

    struct msgbuf msg;
    char buffer[100];

    while (1) {
        if (msgrcv(msgid, &msg, sizeof(msg.text), 1, IPC_NOWAIT) > 0) {
            printf("[MQ ALERT] %s\n", msg.text);
        }

        if (read(fd, buffer, sizeof(buffer)) > 0) {
            printf("[FIFO ALERT] %s\n", buffer);
        }

        sleep(1);
    }
}
