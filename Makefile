CXX = c++
CXXFLAGS ?= -O2
TRACE ?= trace.sim

DIRS := src src/headers src/world src/entities src/entities/animals
SOURCES := $(wildcard $(addsuffix /*.cpp,$(DIRS)))
HEADERS := $(wildcard $(addsuffix /*.h,$(DIRS)))

sim: $(SOURCES) $(HEADERS) Makefile
	$(CXX) -std=c++20 $(CPPFLAGS) $(CXXFLAGS) $(addprefix -I,$(DIRS)) $(LDFLAGS) $(SOURCES) $(LDLIBS) -o $@

.PHONY: run clean

run: sim
	./sim "$(TRACE)"

clean:
	rm -f sim
