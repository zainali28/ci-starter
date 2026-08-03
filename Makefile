# This Makefile is the whole point: it lets you build WITHOUT an IDE,
# just by typing `make`. CI runs these exact same commands.
#
#   make        -> compile the library into a build/ folder
#   make test   -> compile and run the tests
#   make clean  -> delete build output

CC      := gcc
CFLAGS  := -Wall -Wextra -Werror -std=c11
BUILD   := build

# Default target: build the object file
all: $(BUILD)/checksum.o

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/checksum.o: src/checksum.c src/checksum.h | $(BUILD)
	$(CC) $(CFLAGS) -c src/checksum.c -o $@

# Build and run the test program
test: $(BUILD)/test_runner
	./$(BUILD)/test_runner

$(BUILD)/test_runner: tests/test_checksum.c src/checksum.c src/checksum.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_checksum.c src/checksum.c -o $@

clean:
	rm -rf $(BUILD)

.PHONY: all test clean
