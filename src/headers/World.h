#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <cstddef>
#include <memory>
#include <random>

#include "Entity.h"

class World {
public:
    World(int width, int height, std::vector<std::unique_ptr<Entity>> entities, unsigned seed = 0);

    std::size_t total_entities() const;

    const Entity& entity_index(std::size_t index) const;

    int width() const;

    int height() const;

    void step_forward();

private:
    bool in_bounds(Position p) const;

    std::mt19937 random_;
    int width_;
    int height_;
    std::vector<std::unique_ptr<Entity>> entities_;
};

#endif
