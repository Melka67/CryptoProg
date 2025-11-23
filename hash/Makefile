CXX = g++
CXXFLAGS = -std=c++11 -Wall
LIBS = -lcrypto++

hash_program: main.cpp
	$(CXX) $(CXXFLAGS) -o hash_program main.cpp $(LIBS)

clean:
	rm -f hash_program

.PHONY: clean