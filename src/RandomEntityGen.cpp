#include "RandomEntityGen.h"
#include "Rand_int.h"
#include "Rules.h"
#include "EntityState.h"
#include "Entity.h"
#include "Animal.h"

#include <vector>
#include <cstddef>
#include <stdexcept>

RandomEntityGen::RandomEntityGen(int width, int height, int seed)
    : width_(width), height_(height), seed_(seed) {
    if (width_ <= 2 || height_ <= 2) {
        throw std::invalid_argument("board dimensions must be positive and greater than 2 to generate entities");
    }
}

// Could use reserve here instead but may affect performance unknown.
RandomEntityGen::Entities RandomEntityGen::gen(int count) const {
    if (count < 0)
        throw std::invalid_argument("count must be positive");
    if (static_cast<std::size_t>(count) > cell_count())
        throw std::invalid_argument("count must be smaller than available grid places");

    // Might need to error check if size_t to int is too large of a conversion.
    Rand_int rand_index {0, static_cast<int>(cell_count() - 1)};
    Rand_int rand_direction {0,3};
    Rand_int rand_rule {0,2};

    rand_index.seed(seed_);
    rand_direction.seed(seed_ + 1);
    rand_rule.seed(seed_ + 2);

    RandomEntityGen::Entities entities;

    // Potentially need to streamline this.
    std::vector<bool> occupied(cell_count());
    
    // Could be simplified greatly.
    for (int i = 0; i < count; ++i) {
        int pos;
        do {
            pos = rand_index();
        } while (occupied[pos]);

        occupied[pos] = true;

        Position p = {pos % width_, pos / width_};


        Direction d = static_cast<Direction>(rand_direction());
        EntityState es = {p, d};
        int r = rand_rule();
        Rule rule;
        if (r == 0)
            rule = Straight{};
        else if (r == 1)
            rule = TurnWhenBlocked{};
        else
            rule = Dummy{};
        std::unique_ptr<Animal> current = std::make_unique<Animal>(i+1, es, rule);
        entities.push_back(std::move(current));
    }
    return entities;
}

// Duplicated from world, need to change and clean up.
std::size_t RandomEntityGen::cell_count() const { return static_cast<std::size_t>(width_) * height_; }