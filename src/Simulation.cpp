#include "Simulation.h"
#include "Trace.h"

#include <array>
#include<fstream>
#include <cstddef>

Simulation::Simulation(int ticks, World world) : ticks_(ticks), world_(std::move(world)) {
    // Need to add error checking for invariants.
}

void Simulation::run(Trace& t)
{
    t.info(world_.width(), world_.height());
    
    // Array directions.
    constexpr std::array directions{'N', 'E', 'S', 'W'};
    for (int tick = 0; tick <= ticks_; ++tick) {
        if (tick > 0) {
            world_.step_forward();
            t.new_line();
        }

        t.step_info(tick);

        bool first_entity = true;
        for (std::size_t i = 0; i < world_.total_entities(); ++i) {
            const Entity& entity = world_.entity_index(i);
            const auto id = entity.id();
            const auto& state = entity.state();

            const auto [x, y] = state.position;
            const char heading = directions[static_cast<std::size_t>(state.direction)];

            t.loop_info(first_entity, id, x, y, heading);

            first_entity = false;
        }
        t.end_loop_line();
    }
    t.end_line();
}

