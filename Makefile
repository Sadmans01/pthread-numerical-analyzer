CC = cc
CFLAGS = -std=gnu11 -Wall -Wextra -pthread
LDLIBS = -lm -pthread

all: build/numerical-analyzer

build/numerical-analyzer: src/numerical_analyzer.c
	mkdir -p build
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)
