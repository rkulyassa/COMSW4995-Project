#pragma once

#include <fstream>
#include <iostream>
#include <vector>

class World;
struct Consumption;

class Trace {
public:
    Trace(const char* trace_path);

    void close();

    void info(const World& world);

    void step_info(int tick);

    void loop_info(bool first_entity, int id, int x, int y);

    void new_line();

    void end_loop_line(const std::vector<Consumption>& consumptions);

    void end_line();
private:
    const char* trace_path_;
    std::ofstream output_;
};
