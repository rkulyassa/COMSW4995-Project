#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>
#include <utility>

#include "RandomEntityGen.h"
#include "World.h"
#include "Simulation.h"
#include "Trace.h"

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: " << argv[0] << " [sim.trace]\n";
        return 1;
    }
    const char* trace_path = argc == 2 ? argv[1] : "sim.trace";

    constexpr int width = 5;
    constexpr int height = 3;
    constexpr int num_ticks = 10;
    RandomEntityGen generator(width, height, 7);
    auto entities = generator.gen(10);
    World world(width, height, std::move(entities));

    Simulation sim1(num_ticks, std::move(world));

    try {
        Trace trace(trace_path);
        sim1.run(trace);
        trace.close();
    }
    catch (const std::runtime_error& err) {
        std::cerr << err.what() << '\n';
        return 1;
    }
}
