CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -g -O0

run: demo
	./demo

demo: main_demo.c gates.c gates.h
	$(CC) $(CFLAGS) main_demo.c gates.c -o demo

clean:
	rm -f demo

.PHONY: run clean
