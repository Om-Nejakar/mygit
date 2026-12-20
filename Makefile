CXX = g++
CXXFLAGS = -std=c++17 -Wall

# Automatically finds all .cpp files in the root and subfolders
SRCS = $(wildcard *.cpp utils/*.cpp)
TARGET = mygit

all:
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
