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

    Store<Transform2D>      transforms;
    Store<Movement>         movements;
    Store<Physics>          physics;
    Store<Jump>             jumps;
    Store<Collider>         colliders;
    Store<CollisionState>   collisions;
    Store<Sprite>           sprites;
    Store<Animation>        animations;
    Store<Tilemap>          tilemaps;
    Store<Kind>             kinds;
    Store<AI>               ais;
    Store<Inactive>         inactive;
    Store<PlayerControlled> players;
    Store<CameraFollow>     cameraFollows;
    Store<SceneOwner>       sceneOwners;
    Store<FallExit>         fallExits;
    Store<EffectState>      effectStates;
    Store<Overlay>          overlays;
    Store<ViewAnchor>       anchors;

    Entity create() { return next++; }

    void destroy(Entity e)
    {
        transforms.erase(e);   movements.erase(e);     physics.erase(e);
        jumps.erase(e);        colliders.erase(e);     collisions.erase(e);
        sprites.erase(e);      animations.erase(e);    tilemaps.erase(e);
        kinds.erase(e);        ais.erase(e);           inactive.erase(e);
        players.erase(e);      cameraFollows.erase(e); fallExits.erase(e);
        effectStates.erase(e); overlays.erase(e);      anchors.erase(e);
        sceneOwners.erase(e);
    }
};

struct GameContext
{
    AppStatus status         = RUNNING;
    float     previousTicks  = 0.0f;
    float     accumulator    = 0.0f;

    SceneID            currentScene = NO_SCENE;
    SceneID            nextScene    = NO_SCENE;
    std::vector<Entity> sceneEntities;      // destroyed on scene change
    Entity             transition   = 0;    // the screen-effect entity (persists)
    const char        *bgColour     = "#000000";

    Camera2D camera{};
    Vector2  cameraTarget  { 0.0f, 0.0f };
    Vector2  lightPosition { 0.0f, 0.0f };

    Shader shader{};
    bool   shaderLoaded = false;

    Music bgm{};
    Sound jumpSound{};
};

#endif // REGISTRY_H