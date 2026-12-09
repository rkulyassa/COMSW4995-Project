#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>

#include "Rules.h"
#include "World.h"
#include "EntityState.h"
#include "Rand_int.h"

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: " << argv[0] << " [trace.sim]\n";
        return 1;
    }
    const char* trace_path = argc == 2 ? argv[1] : "trace.sim";

    // Random sizes, not needed for right now.
    // constexpr int seed = 999;
    // Rand_int rand_width {3, 50};
    // Rand_int rand_height {3, 50};
    
    using enum Direction;
    constexpr int width = 5;
    constexpr int height = 3;
    constexpr int ticks = 10;
    World world(width, height, {{1, {{0, 1}, east}, Straight{}},
                                {2, {{2, 1}, west}, TurnWhenBlocked{}},
                                {3, {{0, 0}, east}, Dummy{}}});

    // Trace file.
    std::ofstream output(trace_path);
    if (!output) {
        std::cerr << "Could not open trace file " << trace_path << '\n';
        return 1;
    }

    constexpr std::array directions{'N', 'E', 'S', 'W'};
    output << "{\n  \"version\": 2,\n  \"width\": " << width
           << ",\n  \"height\": " << height << ",\n  \"frames\": [\n";
    for (int tick = 0; tick <= ticks; ++tick) {
        if (tick > 0) {
            world.step_forward();
            output << ",\n";
        }
        output << "    {\"phase\": \"Forward\", \"tick\": " << tick << ", \"entities\": [";
        bool first_entity = true;
        for (const auto& [id, state, rule] : world.entities()) {
            const auto [x, y] = state.position;
            const char heading = directions[static_cast<std::size_t>(state.direction)];
            output << (first_entity ? "" : ", ") << "{\"id\": " << id << ", \"x\": " << x
                   << ", \"y\": " << y << ", \"heading\": \"" << heading << "\"}";
            first_entity = false;
        }
        output << "]}";
    }

    output << "\n  ]\n}\n";
    output.close();
    if (!output) {
        std::cerr << "Could not write trace to " << trace_path << '\n';
        return 1;
    }
}
