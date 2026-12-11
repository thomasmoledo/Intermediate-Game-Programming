#ifndef COMPONENTS_H
#define COMPONENTS_H

#include "cs3113.h"

enum Direction  { LEFT, UP, RIGHT, DOWN };
enum EntityType { PLAYER, BLOCK, PLATFORM, NPC, EMPTY };
enum AIType    { WANDERER, FOLLOWER };
enum AIState   { WALKING, IDLE, FOLLOWING };
enum EffectType { NONE, FADEIN, FADEOUT, SHRINK, GROW };

constexpr float EFFECT_SOLID                 = 1.0f,
                EFFECT_CLEAR                 = 0.0f,
                EFFECT_DEFAULT_SPEED         = 0.25f,
                EFFECT_SIZE_SPEED_MULTIPLIER = 100.0f;

// ---------- Physical ----------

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
    Direction facing = RIGHT;
};

struct Physics
{
    Vector2 velocity{ 0.0f, 0.0f };
    Vector2 acceleration{ 0.0f, 0.0f };
};

struct Jump
{
    bool  requested = false;
    float power     = 0.0f;
};

struct Collider
{
    Vector2 dimensions{ 250.0f, 250.0f };
};

struct CollisionState
{
    bool top = false, bottom = false, left = false, right = false;
};

// ---------- Visual ----------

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

struct Tilemap
{
    int columns = 0, rows = 0;
    std::vector<unsigned int> tiles;
    Texture2D atlas{};
    float tileSize     = 0.0f;
    int   atlasColumns = 1, atlasRows = 1;
    std::vector<Rectangle> areas;
    Vector2 origin{ 0.0f, 0.0f };
    float left = 0.0f, right = 0.0f, top = 0.0f, bottom = 0.0f;
};

// ---------- Gameplay ----------

struct Kind     { EntityType type = EMPTY; };
struct AI       { AIType type = WANDERER; AIState state = IDLE; };
struct Inactive {};

struct PlayerControlled {};
struct CameraFollow     {};

// ---------- Scenes ----------
struct SceneOwner { SceneID id = NO_SCENE; };

struct FallExit
{
    float   thresholdY = 0.0f;
    SceneID next       = NO_SCENE;
};

// ---------- Screen effects ----------
struct EffectState
{
    EffectType current = NONE;
    float      speed   = EFFECT_DEFAULT_SPEED;
};

struct Overlay
{
    float   alpha   = EFFECT_SOLID;
    Vector2 size    { 0.0f, 0.0f };
    Vector2 maxSize { 0.0f, 0.0f };
};

struct ViewAnchor
{
    Vector2 origin     { 0.0f, 0.0f };
    Vector2 viewOffset { 0.0f, 0.0f };
};

#endif // COMPONENTS_H