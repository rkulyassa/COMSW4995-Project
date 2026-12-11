#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>
#include <utility>

#include "Animal.h"
#include "Rules.h"
#include "World.h"
#include "EntityState.h"
#include "Rand_int.h"
#include "Simulation.h"
#include "Trace.h"
#include "RandomEntityGen.h"

using Entities = RandomEntityGen::Entities;

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: " << argv[0] << " [sim.trace]\n";
        return 1;
    }
    const char* trace_path = argc == 2 ? argv[1] : "sim.trace";

    using enum Direction;

    constexpr int width = 10;
    constexpr int height = 10;
    constexpr int num_ticks = 20;
    // Random sizes, not needed for right now.
    // constexpr int seed = 999;
    // Rand_int rand_width {3, 50};
    // Rand_int rand_height {3, 50};


    Entities entities;
    RandomEntityGen entity_gen(width, height, 7);
    entities = entity_gen.gen(10);
/**
    entities.push_back(std::make_unique<Animal>(
        1, EntityState{{0, 1}, east}, Straight{}
    ));

    entities.push_back(std::make_unique<Animal>(
        2, EntityState{{2, 1}, west}, TurnWhenBlocked{}
    ));

    entities.push_back(std::make_unique<Animal>(
        3, EntityState{{0, 0}, east}, Dummy{}
    ));
*/
    World world(width, height, std::move(entities));
    
    /**
    Map world(width, height, {{1, {{0, 1}, east}, Straight{}},
                                {2, {{2, 1}, west}, TurnWhenBlocked{}},
                                {3, {{0, 0}, east}, Dummy{}}});
    */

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
