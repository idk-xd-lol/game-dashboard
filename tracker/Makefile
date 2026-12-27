CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -fPIC
LDFLAGS = -shared

TARGET = ../build/libtracker.so
SOURCES = tracker.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	mkdir -p ../build
	$(CC) $(LDFLAGS) -o $@ $^

%.o: %.c tracker.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean

