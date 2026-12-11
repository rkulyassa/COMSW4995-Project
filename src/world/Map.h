#ifndef MAP_H
#define MAP_H

#include <vector>
#include <cstddef>
#include <memory>

#include "World.h"
#include "Entity.h"

class Map : public World {
public:
    Map(int width, int height, std::vector<std::unique_ptr<Entity>> entities);

    const std::vector<std::unique_ptr<Entity>>& entities() const;

    std::size_t total_entities() const;

    const Entity& entity_index(std::size_t index) const;

    int width() const override;

    int height() const override;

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