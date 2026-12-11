#include "Entity.h"

Entity::Entity(int id, Position position)
    : id_(id), position_(position) {}

int Entity::id() const {
    return id_;
}

Position Entity::position() const {
    return position_;
}

void Entity::set_position(Position position) {
    position_ = position;
}
