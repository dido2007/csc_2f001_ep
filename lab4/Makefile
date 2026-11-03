.SUFFIXES:
.SECONDARY:
.PHONY: all clean

CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror -g
LDFLAGS =
LIBS =
BIN = bilbao

all: $(BIN)

bilbao : main.o location.o shortest_path.o
	$(CXX) $(LDFLAGS) -o $@ $^ $(LIBS)



main.o: main.cpp location.h shortest_path.h

location.o: location.cpp location.h
shortest_path.o: shortest_path.cpp shortest_path.h location.h

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(BIN) *.o *~
