CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall
SRC = src/main.cpp src/explorer.cpp
TARGET = file_explorer

all:
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET) *.o
