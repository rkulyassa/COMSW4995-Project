#ifndef ENTITY_H
#define ENTITY_H

#include "EntityState.h"
#include "Rules.h"
// #include "World.h"

class Entity {
public:
    // Could make it protected to convey seperation but it is already abstract.
    Entity(int id, EntityState state);

    //virtual Action decide(const World& map) const = 0;
    virtual Action decide(bool block) const = 0;

    int id() const;
    // Might need to fix
    const EntityState& state() const;

    // Methods for testing:
    void set_position(Position position);
    void set_direction(Direction direction);

    virtual ~Entity() = default;
    
    private:
        int id_;
        EntityState state_;
};

#endif