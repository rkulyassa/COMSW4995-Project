#include "Entity.h"

Entity::Entity(int id, EntityState state)
    : id_(id), state_(state) {}

int Entity::id() const {
    return id_;
}

const EntityState& Entity::state() const {
    return state_;
}

// Added.
void Entity::set_position(Position position) {
    state_.position = position;
}

void Entity::set_direction(Direction direction) {
    state_.direction = direction;
}