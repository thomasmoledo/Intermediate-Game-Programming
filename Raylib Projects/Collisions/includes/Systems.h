#ifndef SYSTEMS_H
#define SYSTEMS_H

#include "Registry.h"

void inputSystem(Registry &reg, GameContext &ctx);
void cameraSystem(Registry &reg, GameContext &ctx);
void movementSystem(Registry &reg, float deltaTime);
void collisionSystem(Registry &reg);
void followCameraSystem(Registry &reg, GameContext &ctx);
void renderSystem(Registry &reg, const Vector3 &origin);
void genCheckedFloor(Registry &reg, Color color1, Color color2);

#endif // SYSTEMS_H