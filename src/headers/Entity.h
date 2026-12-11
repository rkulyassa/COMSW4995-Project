#ifndef ENTITY_H
#define ENTITY_H

struct Position {
    int x;
    int y;
};

class Entity {
public:
    // Could make it protected to convey seperation but it is already abstract.
    Entity(int id, Position position);

    virtual bool moves() const { return true; }
    virtual bool can_eat(const Entity& other) const = 0;

    int id() const;
    Position position() const;

    // Manual setters (intended for testing)
    void set_position(Position position);

    virtual ~Entity() = default;
    
    private:
        int id_;
        Position position_;
};

#endif