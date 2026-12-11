#include "Trace.h"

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

void Trace::info(int width, int height) {
    output_ << "{\n  \"version\": 2,\n  \"width\": " << width
    << ",\n  \"height\": " << height << ",\n  \"frames\": [\n";
}

void Trace::step_info(int tick) {
    output_ << "    {\"phase\": \"Forward\", \"tick\": " << tick << ", \"entities\": [";
}

void Trace::loop_info(bool first_entity, int id, int x, int y, char heading) {
    output_ << (first_entity ? "" : ", ") << "{\"id\": " << id << ", \"x\": " << x
    << ", \"y\": " << y << ", \"heading\": \"" << heading << "\"}";
}

void Trace::new_line() {
    output_ << ",\n";
}

void Trace::end_loop_line() {
    output_ << "]}";
}

void Trace::end_line() {
    output_ << "\n  ]\n}\n";
}