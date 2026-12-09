/**
#ifndef RANDOM_ENTITY_GEN_H
#define RANDOM_ENTITY_GEN_H

#include <vector>
#include <cstddef>

#include "Entity.h"
#include "EntityState.h"

// 20% of the size of the height and width of the entities
// For now keep count and fix the world invariant too if needed.
class RandomEntityGen
{
    public:
    RandomEntityGen(int width, int height, int seed);

    std::vector<Entity> gen(int count) const;

    private:
    int width_;
    int height_;
    int seed_;

    std::size_t cell_count() const;

    // std::size_t cell_index(Position p) const;

    // Random generators could be member variables if needed to generate different arrangements of 
    // the same size seed wise. Unknown atp.
};

#endif

*/