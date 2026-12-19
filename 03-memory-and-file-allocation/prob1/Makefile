
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = memory_allocation
SOURCE = memory.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	gcc $(CFLAGS) $(SOURCE) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
