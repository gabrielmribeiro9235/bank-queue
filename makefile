CC = gcc
CFLAGS = -Wall -Wextra

.PHONY: all clean queue bank-queue

all: main

main: queue/queue.o bank-queue/bank_queue.o main.o
	$(CC) $(CFLAGS) -o main queue/queue.o bank-queue/bank_queue.o main.o

main.o: main.c bank-queue/bank_queue.h queue/queue.h
	$(CC) $(CFLAGS) -c -o main.o main.c

bank-queue/bank_queue.o: bank-queue/bank_queue.c bank-queue/bank_queue.h queue/queue.h
	$(CC) $(CFLAGS) -c -o bank-queue/bank_queue.o bank-queue/bank_queue.c

queue/queue.o: queue/queue.c queue/queue.h
	$(CC) $(CFLAGS) -c -o queue/queue.o queue/queue.c

clean:
	rm -f main main.o queue/*.o bank-queue/*.o