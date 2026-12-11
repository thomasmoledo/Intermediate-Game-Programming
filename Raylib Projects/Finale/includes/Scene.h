#ifndef SCENE_H
#define SCENE_H

#include "Registry.h"

void loadScene(Registry &reg, GameContext &ctx, SceneID id, Vector2 origin);
void unloadScene(Registry &reg, GameContext &ctx);

#endif // SCENE_H