
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = linked_allocation
SOURCE = linked_allocation.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	gcc $(CFLAGS) $(SOURCE) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
