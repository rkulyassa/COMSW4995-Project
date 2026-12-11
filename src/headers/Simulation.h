#ifndef SIMULATION_H
#define SIMULATION_H

#include "World.h"
#include "Trace.h"

#include <fstream>
#include <iostream>

class Simulation {
public:
    Simulation(int ticks, World world);

    void run(Trace* trace);

private:
    int ticks_;
    World world_;
};

#endif


