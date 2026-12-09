#include "Animal.h"

#include <variant>
#include <utility>

Animal::Animal(int id, EntityState state, Rule rule) : Entity(id, state), rule_(std::move(rule)) {}

// Could be blocked instead of &
Action Animal::decide(bool blocked) const {
    return std::visit([&](const auto& rule) { return rule(blocked); }, rule_);

/**
Action Animal::decide(const WorldView&) const {
    return Action::move
}
*/

}