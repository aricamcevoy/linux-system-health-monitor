CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = system_monitor

SRCS = src/main.c src/system_monitor.c
OBJS = $(SRCS:.c=.o)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

clean:
	rm -f $(OBJS) $(TARGET)
