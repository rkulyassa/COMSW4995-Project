#ifndef TRACE_H
#define TRACE_H

#include <fstream>
#include <iostream>

class World;

class Trace {
public:
    Trace(const char* trace_path);

    void close();

    void info(const World& world);

    void step_info(int tick);

    void loop_info(bool first_entity, int id, int x, int y);

    void new_line();

    void end_loop_line();

    void end_line();
private:
    const char* trace_path_;
    std::ofstream output_;
};

#endif
