CXX = g++
CXXFLAGS = -Wall -std=c++11

program: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o program
