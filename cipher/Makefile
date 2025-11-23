CXX = g++
CXXFLAGS = -std=c++11 -Wall
LIBS = -lcrypto++

cipher_program: main.cpp
	$(CXX) $(CXXFLAGS) -o cipher_program main.cpp $(LIBS)

clean:
	rm -f cipher_program

.PHONY: clean