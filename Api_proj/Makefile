CC = gcc
CFLAGS = -Wall -pthread

all:
	$(CC) src/sensor.c -o sensor
	$(CC) src/processor.c -o processor -lpthread
	$(CC) src/logger.c -o logger
	$(CC) src/alert.c -o alert
	$(CC) src/main.c -o main

run:
	./main

clean:
	rm -f sensor processor logger alert main log.txt alert_fifo

test:
	./main test
