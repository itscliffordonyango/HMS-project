CC = gcc
CFLAGS = -Wall -Wextra -g
TARGET = main
SOURCES = $(wildcard *.c)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
