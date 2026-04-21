CXX=g++
CXXFLAGS=-std=c++17 -O2 -Wall -Iinclude

SRC=src/main.cpp src/storage.cpp src/util.cpp

all: task

task: $(SRC)
	$(CXX) $(CXXFLAGS) -o task $(SRC)

clean:
	rm -f task
