#ifndef REGISTRY_H
#define REGISTRY_H
#include "Components.h"

using Entity = std::uint32_t;

template <typename T>
using Store = std::unordered_map<Entity, T>;

struct Registry
{
    Entity next = 0;

    Store<Transform3D>  transforms;
    Store<SceneOwner>   sceneOwners;
    Store<Inactive>     inactive;
    Store<Plane>        planes;
    Store<Player>       players;
    Store<Collider>     colliders;


    Entity create() { return next++; }

    void destroy(Entity e)
    {
        transforms.erase(e);    sceneOwners.erase(e);   inactive.erase(e);
        planes.erase(e);        players.erase(e);       colliders.erase(e);
    }
};

struct GameContext
{
    AppStatus status         = RUNNING;
    float     previousTicks  = 0.0f;
    float     accumulator    = 0.0f;

    SceneID            currentScene = NO_SCENE;
    SceneID            nextScene    = NO_SCENE;
    std::vector<Entity> sceneEntities;
    const char        *bgColour     = "#000000";

    Camera3D camera = { 0 };

    Music bgm{};
};

#endif // REGISTRY_H