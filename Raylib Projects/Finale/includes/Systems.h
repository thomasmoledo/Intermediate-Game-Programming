#ifndef SYSTEMS_H
#define SYSTEMS_H

#include "Scene.h"

bool isColliding(const Registry &reg, Entity a, Entity b);
bool isSolidTileAt(const Tilemap &map, Vector2 position, float *xOverlap, float *yOverlap);

void inputSystem(Registry &reg, GameContext &ctx);
void aiSystem(Registry &reg);

void physicsSystem(Registry &reg, float dt);
void animationSystem(Registry &reg, float dt);
void sceneSystem(Registry &reg, GameContext &ctx);
void cameraSystem(Registry &reg, GameContext &ctx, float originY);

Entity makeScreenEffect(Registry &reg, Vector2 origin, float windowWidth, float windowHeight);
void   startEffect(Registry &reg, Entity e, EffectType type);
void   effectUpdateSystem(Registry &reg, float dt);

void renderSystem(Registry &reg);
void tilemapRenderSystem(Registry &reg);
void effectRenderSystem(Registry &reg);

#endif // SYSTEMS_H