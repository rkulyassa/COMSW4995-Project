#ifndef PLANT_H
#define PLANT_H

#include "Entity.h"
#include "Rules.h"

class Plant : public Entity {
public:

    Plant(int id, EntityState state, Rule rule);

    // WorldView here instead
    Action decide(bool block) const override;

private:
    Rule rule_;
/**
protected:
    Plant(int id, EntityState state);
*/
};

#endif