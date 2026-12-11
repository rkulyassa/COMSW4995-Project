#include "World.h"
#include "Rules.h"
#include "Entity.h"
#include "EntityState.h"

#include <stdexcept>
#include <cstddef>
#include <utility>
#include <algorithm>
#include <variant>
#include <vector>
#include <ranges>

World::World(int width, int height, std::vector<std::unique_ptr<Entity>> entities)
    : width_(width), height_(height), entities_(std::move(entities)) {
    if (width_ <= 0 || height_ <= 0) {
        throw std::invalid_argument("board dimensions must be positive");
    }
    std::ranges::sort(entities_, {}, &Entity::id);
    if (std::ranges::adjacent_find(entities_, {}, &Entity::id) != entities_.end()) {
        throw std::invalid_argument("entity IDs must be unique");
    }
    // Handled in generation too.
    std::vector<bool> occupied(cell_count());
    for (const auto& entity : entities_) {
        const auto position = (*entity).state().position;
        if (!in_bounds(position) || occupied[cell_index(position)]) {
            throw std::invalid_argument("entities must start in distinct cells on the board");
        }
        occupied[cell_index(position)] = true;
    }
    // Add more invariants potentially.
}

std::size_t World::total_entities() const { return std::ranges::size(entities_); }

const Entity& World::entity_index(std::size_t index) const { return *entities_.at(index); }

int World::width() const { return width_; }

int World::height() const { return height_; }

// Advances the current world by one timestep.
void World::step_forward() {
    // Creates another cell vector with each element on the board, and checks for each cell that is currently occupied.
    // Maybe change after.
    std::vector<Cell> cells(cell_count(), Cell::empty);
    for (const auto& entity : entities_) {
        cells[cell_index((*entity).state().position)] = Cell::occupied;
    }

    // Entities are sorted by ID, so the first claim on a free cell wins.
    for (auto& entity : entities_) {
        const auto& state = (*entity).state();
        const auto heading = static_cast<std::size_t>(state.direction);
        const auto offset = offsets[heading];
        const Position target{state.position.x + offset.x, state.position.y + offset.y};
        // A claim does not change what the next entity sees as occupied at tick start.
        // Determines action using visit.
        const bool blocked = !in_bounds(target) || cells[cell_index(target)] == Cell::occupied;
        const auto action = (*entity).decide(blocked);

        if (action == Action::turn) {
            (*entity).set_direction(static_cast<Direction>((heading + 1) % offsets.size()));
        } else if (action == Action::move && !blocked &&
                    cells[cell_index(target)] == Cell::empty) {
            cells[cell_index(target)] = Cell::claimed;

            // state.position = target;
            (*entity).set_position(target);
        }
    }
}

// Takes position copy.
bool World::in_bounds(Position p) const {
    return p.x >= 0 && p.x < width_ && p.y >= 0 && p.y < height_;
}

std::size_t World::cell_count() const { return static_cast<std::size_t>(width_) * height_; }
std::size_t World::cell_index(Position p) const { return static_cast<std::size_t>(p.y) * width_ + p.x; }