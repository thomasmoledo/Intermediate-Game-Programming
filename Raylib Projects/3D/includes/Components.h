#ifndef COMPONENTS_H
#define COMPONENTS_H

#include "cs3113.h"

// ---------- Physical ----------

struct Transform3D
{
    Vector3 position = {};
    Vector3 scale = {};
    Color color = ColorFromHex("#ffffff");
};

struct Heightmap
{
    Image image;
    Texture2D texture;
    Mesh mesh;
    Model model;
};

// ---------- Visual ----------



// ---------- Gameplay ----------

struct Inactive {};

// ---------- Scenes ----------

struct SceneOwner { SceneID id = NO_SCENE; };

#endif // COMPONENTS_H