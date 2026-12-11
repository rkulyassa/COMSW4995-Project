#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <cstddef>
#include <memory>

#include "Entity.h"

class World {
public:
    World(int width, int height, std::vector<std::unique_ptr<Entity>> entities);

    std::size_t total_entities() const;

    const Entity& entity_index(std::size_t index) const;

    int width() const;

    int height() const;

    void step_forward();

private:
    // Nested enum class.
    enum class Cell { empty, occupied, claimed };

    bool in_bounds(Position p) const;
    std::size_t cell_count() const;
    std::size_t cell_index(Position p) const;

    int width_;
    int height_;
    std::vector<std::unique_ptr<Entity>> entities_;
};

#endif