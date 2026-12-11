#ifndef ENTITY_STATE_H
#define ENTITY_STATE_H

#include <array>

// Coordinate on 2D array board.
struct Position {
    int x;
    int y;
};

// Direction corresponding to array offsets.
enum class Direction { north, east, south, west };
inline constexpr std::array offsets{Position{0, -1}, Position{1, 0},
                             Position{0, 1}, Position{-1, 0}};

// State of an entity storing as a composition its position and direction facing.
struct EntityState {
    Position position;
    Direction direction;
};

#endif