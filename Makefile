PROG := alisp
CC   := gcc
SRC  := mpc.c main.c alisp.c

CFLAGS_DEBUG   := -g -O0 -Wall -Wextra -std=c17 -DDEBUG
CFLAGS_RELEASE := -O3 -DNDEBUG -Wall -Wextra -std=c17

LDFLAGS := -ledit

.PHONY: all builddir debug release check clean

all: debug

builddir:
	mkdir -p build/bin

debug: builddir
	$(CC) $(SRC) -o build/bin/$(PROG)-dev $(CFLAGS_DEBUG) $(LDFLAGS)

release: builddir
	$(CC) $(SRC) -o build/bin/$(PROG) $(CFLAGS_RELEASE) $(LDFLAGS)

check: debug
	printf '(+ 1 (* 2 3))\n(/ 100 5 2)\n.exit\n' | ./build/bin/$(PROG)-dev > build/check.out
	printf 'Alisp Version 0.0.1\n7\n10\n' | diff - build/check.out
	./build/bin/$(PROG)-dev examples/arith.al | head -3 > build/check.out
	printf '3\n100\n7\n' | diff - build/check.out

clean:
	rm -rf $(PROG) build
