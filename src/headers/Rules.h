#ifndef RULES_H
#define RULES_H

#include <variant>

// Actions an entity can perform during a simulation tick.
enum class Action { wait, move, turn };

struct Straight {
    Action operator()(bool blocked) const {
        return blocked ? Action::wait : Action::move;
    }
};

struct TurnWhenBlocked {
    Action operator()(bool blocked) const {
        return blocked ? Action::turn : Action::move;
    }
};

struct Dummy {
    Action operator()(bool) const { return Action::wait; }
};

using Rule = std::variant<Straight, TurnWhenBlocked, Dummy>;

#endif