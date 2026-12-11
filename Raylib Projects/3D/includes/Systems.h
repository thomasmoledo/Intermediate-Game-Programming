#ifndef SYSTEMS_H
#define SYSTEMS_H

#include "Scene.h"

void inputSystem(Registry &reg, GameContext &ctx);
void renderSystem(Registry &reg, const Vector3 &origin);

#endif // SYSTEMS_H