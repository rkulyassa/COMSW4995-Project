#include "plant.h"

#include <variant>
#include <utility>

Plant::Plant(int id, EntityState state, Rule rule) : Entity(id, state), rule_(std::move(rule)) {}

// Could be blocked instead of &
Action Plant::decide(bool blocked) const {
    return std::visit([&](const auto& rule) { return rule(blocked); }, rule_);

/**
Action Plant::decide(const WorldView&) const {
    return Action::move
}
*/

}