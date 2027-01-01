CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra

# Every <topic>/<program>/<name>.cpp is a standalone program, built as build/<name>.
SOURCES := $(wildcard */*/*.cpp)
PROGRAMS := $(patsubst %.cpp,build/%,$(notdir $(SOURCES)))
vpath %.cpp $(sort $(dir $(SOURCES)))

all: $(PROGRAMS)

build/%: %.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf build

.PHONY: all clean
