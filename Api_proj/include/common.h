#ifndef COMMON_H
#define COMMON_H

#define SHM_KEY 1234
#define MSG_KEY 5678

typedef struct {
    float temp;
    float humidity;
    float pressure;
    float vibration;
    float voltage;
    int alert;
} Data;

struct msgbuf {
    long type;
    char text[100];
};

