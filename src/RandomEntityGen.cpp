#include "RandomEntityGen.h"
#include "Rand_int.h"
#include "Entity.h"
#include "Carnivore.h"
#include "Herbivore.h"
#include "Plant.h"

#include <vector>
#include <cstddef>
#include <stdexcept>

RandomEntityGen::RandomEntityGen(int width, int height, unsigned seed)
    : width_(width), height_(height), seed_(seed) {
    if (width_ <= 0 || height_ <= 0) {
        throw std::invalid_argument("board dimensions must be positive");
    }
}

RandomEntityGen::Entities RandomEntityGen::gen(int count) const {
    if (count < 0)
        throw std::invalid_argument("count must be positive");
    if (static_cast<std::size_t>(count) > cell_count())
        throw std::invalid_argument("count must be smaller than available grid places");

    Rand_int rand_index {0, static_cast<int>(cell_count() - 1)};
    Rand_int rand_species {0,2};

    rand_index.seed(seed_);
    rand_species.seed(seed_ + 2);

    RandomEntityGen::Entities entities;

    std::vector<bool> occupied(cell_count());

    for (int i = 0; i < count; ++i) {

        // ensure every entity gets a unique position - no overlapping
        int pos;
        do {
            pos = rand_index();
        } while (occupied[pos]);

        occupied[pos] = true;

        const Position position{pos % width_, pos / width_};
        int r = rand_species();
        if (r == 0)
            entities.push_back(std::make_unique<Carnivore>(i + 1, position));
        else if (r == 1)
            entities.push_back(std::make_unique<Herbivore>(i + 1, position));
        else
            entities.push_back(std::make_unique<Plant>(i + 1, position));
    }
    return entities;
}

std::size_t RandomEntityGen::cell_count() const { return static_cast<std::size_t>(width_) * height_; }
