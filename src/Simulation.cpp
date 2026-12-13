#include "Simulation.h"
#include "Trace.h"

#include <vector>

Simulation::Simulation(int ticks, World world) : ticks_(ticks), world_(std::move(world)) {}

void Simulation::run(Trace* trace)
{
    // log initial meta info
    if (trace) trace->info(world_);
    std::vector<Consumption> consumptions;
    
    // main sim loop
    for (int tick = 0; tick <= ticks_; ++tick) {
        // step the world
        consumptions.clear();
        if (tick > 0) world_.step_forward(trace ? &consumptions : nullptr);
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
        trace->end_loop_line(consumptions);
    }
    if (trace) trace->end_line();
}

