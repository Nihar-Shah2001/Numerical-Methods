CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra

all: build/fourier_series build/harmonic_analysis

build/fourier_series: continuous-function/fourier_series.cpp
build/harmonic_analysis: discrete-data/harmonic_analysis.cpp

build/%:
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf build

.PHONY: all clean
