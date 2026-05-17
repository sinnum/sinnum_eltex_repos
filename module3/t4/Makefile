CC = gcc
CFLAGS = -Wall -Wextra

all: task4 sum concat max

task2: task4.c
	$(CC) $(CFLAGS) -o task4 task4.c

# Тестовые программы
sum: sum.c
	$(CC) $(CFLAGS) -o sum sum.c

concat: concat.c
	$(CC) $(CFLAGS) -o concat concat.c

max: max.c
	$(CC) $(CFLAGS) -o max max.c

# Очистка
clean:
	rm -f task4 sum concat max

.PHONY: all clean
