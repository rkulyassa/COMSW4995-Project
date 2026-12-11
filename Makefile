CXX = c++
CXXFLAGS ?= -O2

DIRS := src src/headers src/entities
SOURCES := $(wildcard $(addsuffix /*.cpp,$(DIRS)))
HEADERS := $(wildcard $(addsuffix /*.h,$(DIRS)))

sim: $(SOURCES) $(HEADERS) Makefile
	$(CXX) -std=c++20 $(CPPFLAGS) $(CXXFLAGS) $(addprefix -I,$(DIRS)) $(LDFLAGS) $(SOURCES) $(LDLIBS) -o $@

.PHONY: run clean

run: sim
	./sim "$(TRACE_FILE)" "$(ENTITY_COUNT)" "$(WIDTH)" "$(HEIGHT)" "$(NUM_TICKS)" "$(TRACING)" $(if $(SEED),"$(SEED)")

clean:
	rm -f sim
