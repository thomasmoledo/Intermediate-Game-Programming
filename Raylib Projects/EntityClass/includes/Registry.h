#ifndef REGISTRY_H
#define REGISTRY_H

#include <cstdint>
#include <unordered_map>
#include "Components.h"

using Entity = std::uint32_t;

template <typename T>
using Store = std::unordered_map<Entity, T>;

struct Registry
{
    Entity next = 0;

    Store<Transform2D> transforms;
    Store<Movement>  movements;
    Store<Collider>  colliders;
    Store<Sprite>    sprites;
    Store<Animation> animations;

    Entity create() { return next++; }

    void destroy(Entity e)
    {
        transforms.erase(e);
        movements.erase(e);
        colliders.erase(e);
        sprites.erase(e);
        animations.erase(e);
    }
};

#endif // REGISTRY_H