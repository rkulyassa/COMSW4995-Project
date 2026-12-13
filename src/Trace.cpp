#include "Trace.h"
#include "Carnivore.h"
#include "Herbivore.h"
#include "Plant.h"
#include "World.h"

#include <stdexcept>
#include <format>

Trace::Trace(const char* trace_path) : trace_path_(trace_path), output_(trace_path) {
    // Creates output file, rewrites the current file, or checks the stream state indicating that the file can't be created/opened.
    if (!output_) {
        //<< "Could not open/create trace file " << trace_path << '\n';
        throw std::runtime_error{std::format("Could not open/create trace file: {}", trace_path_)};
    }
}

void Trace::close() {
    output_.close();
    if (!output_) {
        //std::cerr << "Could not write trace to " << trace_path << '\n';
        throw std::runtime_error{std::format("Could not write trace to file: {}", trace_path_)};
    }
}

static const char* species_of(const Entity& entity) {
    if (dynamic_cast<const Carnivore*>(&entity)) return "carnivore";
    if (dynamic_cast<const Herbivore*>(&entity)) return "herbivore";
    if (dynamic_cast<const Plant*>(&entity)) return "plant";
    return "unknown";
}

void Trace::info(const World& world) {
    output_ << "{\n  \"width\": " << world.width()
            << ",\n  \"height\": " << world.height() << ",\n  \"species\": {";
    bool first_entity = true;
    for (const auto& entity : world.entities()) {
        output_ << (first_entity ? "" : ", ") << "\"" << entity->id() << "\": \""
                << species_of(*entity) << "\"";
        first_entity = false;
    }
    output_ << "},\n  \"frames\": [\n";
}

void Trace::step_info(int tick) {
    output_ << "    {\"tick\": " << tick << ", \"entities\": [";
}

void Trace::loop_info(bool first_entity, int id, int x, int y) {
    output_ << (first_entity ? "" : ", ") << "{\"id\": " << id << ", \"x\": " << x
    << ", \"y\": " << y << "}";
}

void Trace::new_line() {
    output_ << ",\n";
}

void Trace::end_loop_line(const std::vector<Consumption>& consumptions) {
    output_ << "], \"consumptions\": [";
    bool first = true;
    for (const auto& event : consumptions) {
        output_ << (first ? "" : ", ") << "{\"consumer\": " << event.consumer
                << ", \"prey\": " << event.prey << ", \"mover\": " << event.mover
                << ", \"x\": " << event.position.x << ", \"y\": " << event.position.y << "}";
        first = false;
    }
    output_ << "]}";
}

void Trace::end_line() {
    output_ << "\n  ]\n}\n";
}
