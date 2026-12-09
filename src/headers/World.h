#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <cstddef>

#include "Entity.h"
#include "EntityState.h"

class World {
public:
    World(int width, int height, std::vector<Entity> entities);

    const std::vector<Entity>& entities() const;

    void step_forward();

private:
    // Nested enum class.
    enum class Cell { empty, occupied, claimed };

    bool in_bounds(Position p) const;
    std::size_t cell_count() const;
    std::size_t cell_index(Position p) const;

    int width_;
    int height_;
    std::vector<Entity> entities_;
};

#endif