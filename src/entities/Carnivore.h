#pragma once

#include "Entity.h"
#include "Herbivore.h"

class Carnivore : public Entity {
public:
    Carnivore(int id, Position position) : Entity(id, position) {}

    bool can_eat(const Entity& other) const override {
        return dynamic_cast<const Herbivore*>(&other) != nullptr;
    }
};
