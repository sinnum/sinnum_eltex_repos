CC = gcc
CFLAGS = -Wall -Wextra

all: task2 sum concat max

task2: task2.c
	$(CC) $(CFLAGS) -o task2 task2.c

# Тестовые программы
sum: sum.c
	$(CC) $(CFLAGS) -o sum sum.c

concat: concat.c
	$(CC) $(CFLAGS) -o concat concat.c

max: max.c
	$(CC) $(CFLAGS) -o max max.c

# Очистка
clean:
	rm -f task2 sum concat max

.PHONY: all clean
