CXXFLAGS ?= -O3 -std=c++17 -Wall -Wextra -pedantic

.PHONY: check clean
check: build/census build/independent
	build/census 100 > build/output.csv
	cmp census.csv build/output.csv
	build/independent 100 > build/independent.csv
	python3 verify.py build/output.csv build/independent.csv

build/%: %.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf build
