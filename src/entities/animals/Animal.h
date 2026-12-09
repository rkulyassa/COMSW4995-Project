#ifndef ANIMAL_H
#define ANIMAL_H

#include "Entity.h"
#include "Rules.h"

class Animal : public Entity {
public:

    Animal(int id, EntityState state, Rule rule);

    // WorldView here instead
    Action decide(bool block) const override;

private:
    Rule rule_;
/**
protected:
    Animal(int id, EntityState state);
*/
};

#endif