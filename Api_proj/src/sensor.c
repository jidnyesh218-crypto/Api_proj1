#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    srand(1);
    int counter = 0;

    while (1) {
        float temp = 40 + rand() % 30;
        float hum = 50 + rand() % 30;
        float press = 1.0 + (rand() % 10) / 10.0;
        float vib = rand() % 5;
        float volt = 220 + rand() % 20;

        // Fault injection
        if (counter % 5 == 0) {
            temp = 90;
            hum = 80;
            printf("[FAULT] Temperature spike!\n");
        }

        printf("%.2f %.2f %.2f %.2f %.2f\n",
               temp, hum, press, vib, volt);

        fflush(stdout);
        counter++;
        sleep(1);
    }
}
