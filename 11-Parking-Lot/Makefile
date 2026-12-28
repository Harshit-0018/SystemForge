CXXFLAGS ?= -O2 -Wall -Wextra -Wpedantic
FLAGS = $(CXXFLAGS) -std=c++20 -pthread -Isrc

.PHONY: demo test clean
demo: build/demo
	./build/demo

test: build/tests
	./build/tests

build/demo: src/main.cpp src/parking.hpp
	mkdir -p build
	$(CXX) $(FLAGS) $< -o $@

build/tests: tests/parking_test.cpp src/parking.hpp
	mkdir -p build
	$(CXX) $(FLAGS) $< -o $@

clean:
	rm -f build/demo build/tests
