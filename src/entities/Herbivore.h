#pragma once

#include "Entity.h"
#include "Plant.h"

class Herbivore : public Entity {
public:
    Herbivore(int id, Position position) : Entity(id, position) {}

    bool can_eat(const Entity& other) const override {
        return dynamic_cast<const Plant*>(&other) != nullptr;
    }
};
