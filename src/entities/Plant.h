#pragma once

#include "Entity.h"

class Plant : public Entity {
public:
    Plant(int id, Position position) : Entity(id, position) {}

    bool moves() const override { return false; }
    bool can_eat(const Entity&) const override { return false; }
};
