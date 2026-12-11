
#pragma once

#include <vector>
#include <memory>
#include <cstddef>

#include "Entity.h"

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
};
