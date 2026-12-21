CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = red_black_tree
OBJECTS = main.o red_black_tree.o

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

main.o: main.c red_black_tree.h
	$(CC) $(CFLAGS) -c main.c

red_black_tree.o: red_black_tree.c red_black_tree.h
	$(CC) $(CFLAGS) -c red_black_tree.c

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean
