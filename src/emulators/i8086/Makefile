CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -g -O0

run: test
	./test

test: main_test.c cpu.c cpu.h
	$(CC) $(CFLAGS) main_test.c cpu.c -o test

clean:
	rm -f test

.PHONY: run clean
