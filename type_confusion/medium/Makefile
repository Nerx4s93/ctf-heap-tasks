CC ?= gcc
CFLAGS ?= -O0 -g -Wall -Wextra -fno-pie -no-pie
TARGET := task

all: $(TARGET)

$(TARGET): src.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)

.PHONY: all clean
