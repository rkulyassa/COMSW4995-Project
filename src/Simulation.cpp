#include "Simulation.h"
#include "Trace.h"

#include<fstream>

Simulation::Simulation(int ticks, World world) : ticks_(ticks), world_(std::move(world)) {
    // Need to add error checking for invariants.
}

void Simulation::run(Trace* trace)
{
    // log initial meta info
    if (trace) trace->info(world_);
    
    // main sim loop
    for (int tick = 0; tick <= ticks_; ++tick) {
        // step the world
        if (tick > 0) world_.step_forward();
        if (!trace) continue;

        if (tick > 0) trace->new_line();
        trace->step_info(tick);

        // log info for each entity
        bool first_entity = true;
        for (const auto& entity : world_.entities()) {
            const auto id = entity->id();
            const auto [x, y] = entity->position();

            trace->loop_info(first_entity, id, x, y);

            first_entity = false;
        }
        trace->end_loop_line();
    }
    if (trace) trace->end_line();
}

