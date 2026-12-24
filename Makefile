CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
.PHONY: all test clean
all: worker
worker: src/main.cpp src/worker.cpp src/worker.hpp
	$(CXX) $(CXXFLAGS) -Isrc src/main.cpp src/worker.cpp -o $@
tests/unit: tests/unit.cpp src/worker.cpp src/worker.hpp
	$(CXX) $(CXXFLAGS) -Isrc tests/unit.cpp src/worker.cpp -o $@
test: worker tests/unit
	./tests/unit
	python3 tests/console.py
clean:
	rm -f worker tests/unit
