#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/shm.h>
#include "../include/common.h"

int main() {
    int shmid = shmget(SHM_KEY, sizeof(Data), 0666);
    Data *d = (Data *)shmat(shmid, NULL, 0);

    int fd = open("log.txt", O_CREAT | O_RDWR, 0666);

    int count = 0;
    write(fd, "Records: 0\n", 11);

    while (1) {
        char buf[200];

        sprintf(buf,
                "Temp=%.1f Hum=%.1f Alert=%d\n",
                d->temp, d->humidity, d->alert);

        write(fd, buf, sizeof(buf));

        count++;
        lseek(fd, 0, SEEK_SET);

        char header[50];
        sprintf(header, "Records: %d\n", count);
        write(fd, header, sizeof(header));

        sleep(2);
    }
}
