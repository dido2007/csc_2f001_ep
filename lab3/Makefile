.SUFFIXES:
.SECONDARY:
.PHONY: all clean

CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
LDFLAGS =
LIBS =
BIN = army-pokemon army-zombie

all: $(BIN)

army-%: main.o monster.o army-%.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

main.o: main.c army.h monster.h macro.h
monster.o: monster.c monster.h macro.h
army-pokemon.o: army-pokemon.c army.h monster.h macro.h
army-zombie.o: army-zombie.c army.h monster.h macro.h

%.o: %.c
	$(CC) $(CFLAGS) -o $@ -c $<

clean:
	rm -f $(BIN) *.o *~
