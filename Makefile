CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
TARGET = sim-virtual

SRCS = main.c log_reader.c simulacao.c algoritmos.c paginacao.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean