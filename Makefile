CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude
SRC      = $(wildcard src/*.cpp)
OBJ      = $(patsubst src/%.cpp, build/%.o, $(SRC))
TARGET   = bin/sort-bench

.PHONY: all clean run

all: dirs $(TARGET)

dirs:
	@mkdir -p build bin

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -rf build bin
