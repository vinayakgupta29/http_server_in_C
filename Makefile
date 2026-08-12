CC := gcc
CC := gcc

CFLAGS := -Wall -Wextra -I./src/include

TARGET := ./bin/server

SRC := $(wildcard ./src/*.c)
OBJ := $(patsubst ./src/%.c,./bin/obj/%.o,$(SRC))

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJ)
	@mkdir -p ./bin
	$(CC) $(OBJ) -o $(TARGET)

./bin/obj/%.o: ./src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	$(TARGET)

clean:
	rm -rf ./bin
