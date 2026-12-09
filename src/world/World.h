#ifndef WORLD_H
#define WORLD_H

class World {
public:

    virtual int width() const = 0;

    virtual int height() const = 0;

    virtual ~World() = default;
};

#endif