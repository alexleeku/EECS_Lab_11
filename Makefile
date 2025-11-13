CXX = g++
CXXFLAGS = -std=c++11 -Wall

all: lab11

lab11: main.o Matrix.o
	$(CXX) $(CXXFLAGS) main.o Matrix.o -o lab11

main.o: main.cpp Matrix.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Matrix.o: Matrix.cpp Matrix.h
	$(CXX) $(CXXFLAGS) -c Matrix.cpp

clean:
	rm -f *.o lab11
