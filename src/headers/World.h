#pragma once

#include <vector>
#include <memory>
#include <random>

#include "Entity.h"

struct Consumption {
    int consumer;
    int prey;
    int mover;
    Position position;
};

class World {
public:
    World(int width, int height, std::vector<std::unique_ptr<Entity>> entities, unsigned seed = 0);

    const std::vector<std::unique_ptr<Entity>>& entities() const;

    int width() const;

    int height() const;

    void step_forward(std::vector<Consumption>* consumptions = nullptr);

private:
    bool in_bounds(Position p) const;

    std::mt19937 random_;
    int width_;
    int height_;
    std::vector<std::unique_ptr<Entity>> entities_;
};
