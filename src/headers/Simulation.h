#ifndef SIMULATION_H
#define SIMULATION_H

#include "Map.h"
#include "Trace.h"

#include <fstream>
#include <iostream>

class Simulation {
public:
    Simulation(int ticks, Map world);

    void run(Trace& t);

private:
    int ticks_;
    Map world_;
};

#endif


