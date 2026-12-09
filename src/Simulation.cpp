#include "Simulation.h"
#include "Trace.h"

#include <array>
#include<fstream>
#include <cstddef>

Simulation::Simulation(int ticks, World world):ticks_(ticks), world_(world) {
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
        for (const auto& [id, state, rule] : world_.entities()) {
            const auto [x, y] = state.position;
            const char heading = directions[static_cast<std::size_t>(state.direction)];

            t.loop_info(first_entity, id, x, y, heading);

            first_entity = false;
        }
        t.end_loop_line();
    }
    t.end_line();
}

