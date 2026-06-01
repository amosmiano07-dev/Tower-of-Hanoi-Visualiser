CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

.PHONY: all clean test

all: hanoi tests

hanoi: main.cpp hanoi.cpp hanoi.h
	$(CXX) $(CXXFLAGS) -o hanoi main.cpp hanoi.cpp

tests: tests.cpp hanoi.cpp hanoi.h
	$(CXX) $(CXXFLAGS) -o tests tests.cpp hanoi.cpp

test: tests
	./tests

clean:
	rm -f hanoi tests
