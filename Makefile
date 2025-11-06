CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2

all: lab10

lab10: lab10.o
	$(CXX) $(CXXFLAGS) -o lab10 lab10.o

lab10.o: lab10.cpp
	$(CXX) $(CXXFLAGS) -c lab10.cpp

clean:
	rm -f lab10 lab10.o
