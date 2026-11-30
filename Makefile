CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
.PHONY: all test clean
all: simulador
simulador: main.o disco.o
	$(CC) $(CFLAGS) $^ -o $@
main.o disco.o: disco.h
tests/test_disco: tests/test_disco.c disco.c disco.h
	$(CC) $(CFLAGS) -I. tests/test_disco.c disco.c -o $@
test: tests/test_disco simulador
	./tests/test_disco
	sh tests/integracion.sh
clean:
	rm -f simulador main.o disco.o tests/test_disco
