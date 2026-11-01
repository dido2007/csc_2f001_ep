.SUFFIXES:
.SECONDARY:
.PHONY: all clean

CC = g++ -std=c++20
CFLAGS = -Wall -Wextra -Werror -g
LDFLAGS =
LIBS =
BIN = bilbao

all: $(BIN)

bilbao : main.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)



main.o: main.c++

%.o: %.c++
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(BIN) *.o *~
