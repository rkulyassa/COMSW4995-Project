#ifndef ENTITY_H
#define ENTITY_H

#include "EntityState.h"
#include "Rules.h"

struct Entity {
    int id;
    EntityState state;
    Rule rule;
};

#endif