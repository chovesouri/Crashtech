EXEC = crashTech


CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = 


SRCS = $(wildcard *.c)


OBJS = $(SRCS:.c=.o)


all: $(EXEC)


$(EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)


%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f $(OBJS) $(EXEC)

.PHONY: all clean
