#pragma once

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


