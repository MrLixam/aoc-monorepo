CXX := clang++
CXXFLAGS := -Wall -Wextra -O3
DEBUGFLAGS := -Wall -Wextra -g -O0 -DDEBUG -fsanitize=address,undefined

.PHONY: all debug clean

all: part1 part2

part1: part1.cpp
	$(CXX) $(CXXFLAGS) -o $@ $< $(LDFLAGS)

part2: part2.cpp
	$(CXX) $(CXXFLAGS) -I/usr/include/eigen3.hpp -o $@ $< $(LDFLAGS)

debug: clean
	$(MAKE) CXXFLAGS="$(DEBUGFLAGS)" all

clean:
	rm -f part1 part2 .flags