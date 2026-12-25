CFLAGS = -std=c11 -Wall -Wextra -Werror -Isrc
SOURCES = src/junction.c src/patient.c
HEADERS = src/junction.h src/patient.h

all: build/simulation

build/simulation: sim/main.c $(SOURCES) $(HEADERS)
	mkdir -p build
	$(CC) $(CFLAGS) sim/main.c $(SOURCES) -o $@

build/tests: tests/tests.c $(SOURCES) $(HEADERS)
	mkdir -p build
	$(CC) $(CFLAGS) -fsanitize=address,undefined tests/tests.c $(SOURCES) -o $@

run: build/simulation
	./build/simulation

test: build/tests
	./build/tests

clean:
	rm -rf build

.PHONY: all run test clean
