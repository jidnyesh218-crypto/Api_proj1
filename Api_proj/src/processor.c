#include <stdio.h>
#include <pthread.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <fcntl.h>
#include <unistd.h>
#include "../include/common.h"

Data data;
pthread_mutex_t lock;

int shmid;
Data *shm_ptr;
int msgid;
int fifo_fd;

int TEMP_MAX = 70, HUM_MAX = 70;

void load_config() {
    FILE *fp = fopen("config.txt", "r");
    if (fp) {
        fscanf(fp, "TEMP_MAX=%d\nHUM_MAX=%d", &TEMP_MAX, &HUM_MAX);
        fclose(fp);
    }
}

void *process_thread(void *arg) {
    while (1) {
        scanf("%f %f %f %f %f",
              &data.temp,
              &data.humidity,
              &data.pressure,
              &data.vibration,
              &data.voltage);

        pthread_mutex_lock(&lock);

        if (data.temp > TEMP_MAX && data.humidity > HUM_MAX)
            data.alert = 2;
        else if (data.temp > 60)
            data.alert = 1;
        else
            data.alert = 0;

        *shm_ptr = data;

        printf("[PROCESS] Temp=%.1f Hum=%.1f Status=%d\n",
               data.temp, data.humidity, data.alert);

        pthread_mutex_unlock(&lock);
    }
}

void *alert_thread(void *arg) {
    struct msgbuf msg;
    msg.type = 1;

    while (1) {
        pthread_mutex_lock(&lock);

        if (data.alert == 2) {
            sprintf(msg.text,
                    "CRITICAL ALERT! Temp=%.1f Hum=%.1f",
                    data.temp, data.humidity);

            msgsnd(msgid, &msg, sizeof(msg.text), 0);
            write(fifo_fd, msg.text, sizeof(msg.text));
        }

        pthread_mutex_unlock(&lock);
        sleep(1);
    }
}

int main() {
    pthread_t t1, t2;

    pthread_mutex_init(&lock, NULL);

    load_config();

    shmid = shmget(SHM_KEY, sizeof(Data), 0666 | IPC_CREAT);
    shm_ptr = (Data *)shmat(shmid, NULL, 0);

    msgid = msgget(MSG_KEY, 0666 | IPC_CREAT);

    fifo_fd = open("alert_fifo", O_WRONLY);

    pthread_create(&t1, NULL, process_thread, NULL);
    pthread_create(&t2, NULL, alert_thread, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}
