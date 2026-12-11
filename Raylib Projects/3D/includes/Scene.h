#ifndef SCENE_H
#define SCENE_H

#include "Registry.h"

void loadScene(Registry &reg, GameContext &ctx, SceneID id, Vector3 origin);
void unloadScene(Registry &reg, GameContext &ctx);

#endif // SCENE_H