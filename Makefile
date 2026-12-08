CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -pedantic -O2
LDLIBS = -lm

main: main.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

run: main
	./main

clean:
	rm -f main

.PHONY: run clean
