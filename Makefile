CXX := g++
CXXFLAGS := -O2 -std=gnu++17 -static -s

all: code

code: main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f code *.o
