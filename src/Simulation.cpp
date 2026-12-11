#include "Simulation.h"
#include "Trace.h"

#include<fstream>
#include <cstddef>

Simulation::Simulation(int ticks, World world) : ticks_(ticks), world_(std::move(world)) {
    // Need to add error checking for invariants.
}

void Simulation::run(Trace& t)
{
    // log initial meta info
    t.info(world_.width(), world_.height());
    
    // main sim loop
    for (int tick = 0; tick <= ticks_; ++tick) {
        // step the world
        if (tick > 0) {
            world_.step_forward();
            t.new_line();
        }

        t.step_info(tick);

        // log info for each entity
        bool first_entity = true;
        for (std::size_t i = 0; i < world_.total_entities(); ++i) {
            const Entity& entity = world_.entity_index(i);
            const auto id = entity.id();
            const auto [x, y] = entity.position();

            t.loop_info(first_entity, id, x, y);

            first_entity = false;
        }
        t.end_loop_line();
    }
    t.end_line();
}

