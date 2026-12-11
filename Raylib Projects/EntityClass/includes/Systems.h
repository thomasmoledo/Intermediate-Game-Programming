#ifndef SYSTEMS_H
#define SYSTEMS_H

#include "Registry.h"

void movementSystem(Registry &w, float dt);
void animationSystem(Registry &w, float dt);
void renderSystem(Registry &w);

bool isColliding(const Registry &w, Entity a, Entity b);

#endif // SYSTEMS_H