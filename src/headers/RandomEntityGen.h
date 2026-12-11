
#ifndef RANDOM_ENTITY_GEN_H
#define RANDOM_ENTITY_GEN_H

#include <vector>
#include <memory>
#include <cstddef>

#include "Entity.h"

// 20% of the size of the height and width of the entities
// For now keep count and fix the world invariant too if needed.
class RandomEntityGen
{
    public:
    using  Entities = std::vector<std::unique_ptr<Entity>>;
    RandomEntityGen(int width, int height, unsigned seed);

    Entities gen(int count) const;

    private:
    int width_;
    int height_;
    unsigned seed_;

    std::size_t cell_count() const;

    // std::size_t cell_index(Position p) const;

    // Random generators could be member variables if needed to generate different arrangements of 
    // the same size seed wise. Unknown atp.
};

#endif
