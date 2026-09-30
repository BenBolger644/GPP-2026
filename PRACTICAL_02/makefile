CXX = g++
CXXFLAGS= -g -O0 -Wall -Wextra -std=c++17 -static

# Every .cpp file inside the src folder
SRCS = $(wildcard src/*.cpp)
# turn each name.cpp into name.exe (eg. ex1_declare.cpp becomes ex1_ddeclare.exe)
BINS = $(patsubst src/%.cpp,%.exe,$(SRCS))

build: $(BINS)

%.exe: src/%.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f *.exe

.PHONY: build clean