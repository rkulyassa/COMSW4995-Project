CXX = c++
CXXFLAGS ?= -O2
TRACE_FILE ?= sim.trace

DIRS := src src/headers src/world src/entities src/entities/animals
DIRS := src src/headers src/entities src/entities/animals
SOURCES := $(wildcard $(addsuffix /*.cpp,$(DIRS)))
HEADERS := $(wildcard $(addsuffix /*.h,$(DIRS)))

sim: $(SOURCES) $(HEADERS) Makefile
	$(CXX) -std=c++20 $(CPPFLAGS) $(CXXFLAGS) $(addprefix -I,$(DIRS)) $(LDFLAGS) $(SOURCES) $(LDLIBS) -o $@

.PHONY: run clean

run: sim
	./sim "$(TRACE_FILE)"

clean:
	rm -f sim