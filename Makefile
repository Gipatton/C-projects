CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2 -Iinclude

all: vectorlab test_dynarray

vectorlab: src/main.cpp include/dynarray.hpp include/vec3.hpp
	$(CXX) $(CXXFLAGS) -o $@ src/main.cpp

test_dynarray: tests/test_dynarray.cpp include/dynarray.hpp include/vec3.hpp
	$(CXX) $(CXXFLAGS) -o $@ tests/test_dynarray.cpp

test: test_dynarray
	./test_dynarray

clean:
	rm -f vectorlab test_dynarray

.PHONY: all test clean
