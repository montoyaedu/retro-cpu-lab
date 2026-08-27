CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -g -O0

run: demo
	./demo

demo: main_demo.c sap1.c sap1.h
	$(CC) $(CFLAGS) main_demo.c sap1.c -o demo

clean:
	rm -f demo

.PHONY: run clean
