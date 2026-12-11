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

struct Player
{
    float jumpPower;
    float gravity;
    Vector3 velocity;
    Vector3 previousPosition;
    bool isGrounded;
    bool jumpRequested;
};

struct Collider {};

struct Plane
{
    Texture2D checkedTex;
    Mesh planeMesh;
    Model groundModel;
};

// ---------- Visual ----------

struct CameraValues
{
    float yaw;
    float pitch;
};

// ---------- Gameplay ----------

struct Inactive {};

// ---------- Scenes ----------

struct SceneOwner { SceneID id = NO_SCENE; };

#endif // COMPONENTS_H