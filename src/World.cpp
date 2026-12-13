#include "World.h"
#include "Entity.h"

#include <stdexcept>
#include <cstddef>
#include <utility>
#include <algorithm>
#include <array>
#include <set>

namespace {
constexpr std::array offsets{Position{0, -1}, Position{1, 0},
                             Position{0, 1}, Position{-1, 0}};
}

World::World(int width, int height, std::vector<std::unique_ptr<Entity>> entities, unsigned seed)
    : random_(seed), width_(width), height_(height), entities_(std::move(entities)) {
    if (width_ <= 0 || height_ <= 0) {
        throw std::invalid_argument("board dimensions must be positive");
    }

    // sort entities based on ID, ascending (preserves determinism)
    std::ranges::sort(entities_, {}, &Entity::id);
    if (std::ranges::adjacent_find(entities_, {}, &Entity::id) != entities_.end()) {
        throw std::invalid_argument("entity IDs must be unique");
    }

    // prevent initial collisions
    std::set<std::pair<int, int>> occupied;
    for (const auto& entity : entities_) {
        const auto position = entity->position();
        if (!in_bounds(position) || !occupied.emplace(position.x, position.y).second) {
            throw std::invalid_argument("entities must start in distinct cells on the board");
        }
    }
}

const std::vector<std::unique_ptr<Entity>>& World::entities() const { return entities_; }

int World::width() const { return width_; }

int World::height() const { return height_; }

// Advances the current world by one timestep/tick.
void World::step_forward(std::vector<Consumption>* consumptions) {
    // process all entities in order of ID
    for (auto& entity : entities_) {
        // skip static entities
        if (!entity || !entity->moves()) continue;

        // determine which directions the entity can move
        const Position from = entity->position();
        std::array<std::size_t, offsets.size()> directions;
        int count = 0;
        for (std::size_t d = 0; d < offsets.size(); ++d) {
            if (in_bounds({from.x + offsets[d].x, from.y + offsets[d].y})) {
                directions[count++] = d;
            }
        }
        if (count == 0) continue;

        // pick a direction at random
        const auto direction = directions[std::uniform_int_distribution<int>(0, count - 1)(random_)];

        // get the entity's new position
        const auto offset = offsets[direction];
        const Position target{from.x + offset.x, from.y + offset.y};

        // collision detection: determine if there is currently an entity in the target position
        auto occupant = std::ranges::find_if(entities_, [target](const auto& candidate) {
            if (!candidate) return false;
            const auto position = candidate->position();
            return position.x == target.x && position.y == target.y;
        });

        // if an occupant was found and should be eaten, delete it
        if (occupant != entities_.end()) {
            if (!entity->can_eat(**occupant)) {
                if ((*occupant)->can_eat(*entity)) {
                    if (consumptions) {
                        consumptions->push_back({(*occupant)->id(), entity->id(), entity->id(), target});
                    }
                    entity.reset();
                }
                continue;
            }
            if (consumptions) {
                consumptions->push_back({entity->id(), (*occupant)->id(), entity->id(), target});
            }
            occupant->reset();
        }

        // finally, update entity position
        entity->set_position(target);
    }

    // cleanup nullptrs
    std::erase(entities_, nullptr);
}

bool World::in_bounds(Position p) const {
    return p.x >= 0 && p.x < width_ && p.y >= 0 && p.y < height_;
}
