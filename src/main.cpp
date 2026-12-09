#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>

#include "Rules.h"
#include "World.h"
#include "EntityState.h"
#include "Rand_int.h"
#include "Simulation.h"
#include "Trace.h"

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: " << argv[0] << " [trace.sim]\n";
        return 1;
    }
    const char* trace_path = argc == 2 ? argv[1] : "trace.sim";

    using enum Direction;

    constexpr int width = 5;
    constexpr int height = 3;
    constexpr int ticks = 10;
    // Random sizes, not needed for right now.
    // constexpr int seed = 999;
    // Rand_int rand_width {3, 50};
    // Rand_int rand_height {3, 50};
    
    World world(width, height, {{1, {{0, 1}, east}, Straight{}},
                                {2, {{2, 1}, west}, TurnWhenBlocked{}},
                                {3, {{0, 0}, east}, Dummy{}}});

    
    Simulation sim1(ticks, world);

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
