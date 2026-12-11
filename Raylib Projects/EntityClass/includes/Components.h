#ifndef COMPONENTS_H
#define COMPONENTS_H

#include <map>
#include <vector>
#include "cs3113.h"

enum Direction { LEFT, UP, RIGHT, DOWN };

struct Transform2D
{
    Vector2 position{ 0.0f, 0.0f };
    Vector2 scale{ 250.0f, 250.0f };
    float   angle = 0.0f;
};

struct Movement
{
    Vector2   direction{ 0.0f, 0.0f };
    int       speed  = 200;
    Direction facing = DOWN;
};

struct Collider
{
    Vector2 dimensions{ 250.0f, 250.0f };
};

struct Sprite
{
    Texture2D   texture{};
    TextureType type = SINGLE;
    Vector2     sheetDimensions{ 0.0f, 0.0f };
};

struct Animation
{
    std::map<Direction, std::vector<int>> atlas;
    int   frameSpeed   = 14;
    int   currentFrame = 0;
    float time         = 0.0f;
};

#endif // COMPONENTS_H