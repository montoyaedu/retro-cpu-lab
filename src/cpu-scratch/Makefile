CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -g -O0

run: demo
	./demo

demo: main_demo.c toycpu.c toycpu.h ../logic/gates.c ../logic/gates.h
	$(CC) $(CFLAGS) main_demo.c toycpu.c ../logic/gates.c -o demo

clean:
	rm -f demo

.PHONY: run clean
