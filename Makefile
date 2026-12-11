EXEC = crashTech


CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = 


SRCS = main.c Lecture.c donneesAnnee.c donneesCrash.c Age_Data.c
HDRS = Lecture.h donneesAnnee.h donneesCrash.h Age_Data.h


OBJS = $(SRCS:.c=.o)


all: $(EXEC)


$(EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)


%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f $(OBJS) $(EXEC)

.PHONY: all clean
