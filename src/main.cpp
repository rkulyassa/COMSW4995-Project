#include <charconv>
#include <chrono>
#include <climits>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string_view>
#include <utility>

#include "RandomEntityGen.h"
#include "World.h"
#include "Simulation.h"
#include "Trace.h"

int main(int argc, char* argv[]) {
    if (argc < 7 || argc > 8 || argv[1][0] == '\0') {
        std::cerr << "Usage: " << argv[0]
                  << " trace_path entity_count width height num_ticks on|off [seed]\n";
        return 1;
    }
    const char* trace_path = argv[1];
    const std::string_view tracing = argv[6];
    if (tracing != "on" && tracing != "off") {
        std::cerr << "Tracing must be on or off.\n";
        return 1;
    }

    int entity_count;
    int width;
    int height;
    int num_ticks;
    int seed_arg;

    const auto parse_arg = [&](int index, const char* name, int& value) {
        const std::string_view arg = argv[index];
        const char* end = arg.data() + arg.size();
        const auto [ptr, ec] = std::from_chars(arg.data(), end, value);
        if (ec == std::errc{} && ptr == end && value >= 0) return true;
        std::cerr << name << " must be a nonnegative integer.\n";
        return false;
    };

    if (!parse_arg(2, "Entity count", entity_count) ||
        !parse_arg(3, "Width", width) ||
        !parse_arg(4, "Height", height) ||
        !parse_arg(5, "Tick count", num_ticks) ||
        (argc == 8 && !parse_arg(7, "Seed", seed_arg))) {
        return 1;
    }

    if (width < 3 || height < 3) {
        std::cerr << "Width and height must each be at least 3.\n";
        return 1;
    }
    if (width > INT_MAX / height) {
        std::cerr << "The board is too large.\n";
        return 1;
    }
    if (entity_count > width * height) {
        std::cerr << "Entity count exceeds the number of cells.\n";
        return 1;
    }
    if (num_ticks >= INT_MAX) {
        std::cerr << "Tick count is too large.\n";
        return 1;
    }

    const auto start = std::chrono::steady_clock::now();
    try {
        // use std::random_device if seed isn't supplied by the user
        const unsigned seed = argc == 8 ? static_cast<unsigned>(seed_arg) : std::random_device{}();

        RandomEntityGen generator(width, height, seed);
        auto entities = generator.gen(entity_count);
        World world(width, height, std::move(entities), seed);
        Simulation sim1(num_ticks, std::move(world));

        if (tracing == "on") {
            Trace trace(trace_path);
            sim1.run(&trace);
            trace.close();
        } else {
            sim1.run(nullptr);
        }
    }
    catch (const std::runtime_error& err) {
        std::cerr << err.what() << '\n';
        return 1;
    }

    const std::chrono::duration<double, std::milli> elapsed =
        std::chrono::steady_clock::now() - start;
    std::cout << elapsed.count() << '\n';
}
