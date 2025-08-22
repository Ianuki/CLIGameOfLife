CXX = g++
CXXFLAGS = -std=c++17 -Wall
CXXLIBS = -lncurses

SRCS = $(wildcard Source/*.c++)

build: $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $(SRCS) $(CXXLIBS)

clean:
	rm -f build

.PHONY: clean