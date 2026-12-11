#include "Scene.h"

constexpr int   LEVEL_WIDTH             = 14,
                LEVEL_HEIGHT            = 8;
constexpr float TILE_DIMENSION          = 75.0f,
                ACCELERATION_OF_GRAVITY = 981.0f,
                END_GAME_THRESHOLD      = 800.0f;

static const unsigned int LEVEL_TILES[LEVEL_WIDTH * LEVEL_HEIGHT] = {
    4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
    4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
    4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
    4, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0, 4,
    4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 4,
    4, 2, 2, 2, 0, 0, 0, 2, 2, 2, 3, 3, 3, 4,
    4, 3, 3, 3, 0, 0, 0, 3, 3, 3, 3, 3, 3, 4,
    4, 3, 3, 3, 0, 0, 0, 3, 3, 3, 3, 3, 3, 4
};

// Per-level data. Indexed by SceneID.
struct LevelDef
{
    const char         *bgColour;
    const unsigned int *tiles;
    SceneID             fallsTo;   // scene to go to if the player falls out; NO_SCENE = none
};

static const LevelDef LEVELS[] = {
    { "#C0897E", LEVEL_TILES, LEVEL_B  },   // LEVEL_A
    { "#011627", LEVEL_TILES, LEVEL_A },   // LEVEL_B
};

static const std::map<Direction, std::vector<int>> PLAYER_ATLAS = {
    { DOWN,  {  0,  1,  2,  3,  4,  5,  6,  7 } },
    { LEFT,  {  8,  9, 10, 11, 12, 13, 14, 15 } },
    { UP,    { 24, 25, 26, 27, 28, 29, 30, 31 } },
    { RIGHT, { 40, 41, 42, 43, 44, 45, 46, 47 } },
};

static Entity createInScene(Registry &reg, SceneID id)
{
    Entity e = reg.create();
    reg.sceneOwners[e] = { id };
    return e;
}

/**
 * Creates a Tilemap component with the specified parameters.
 * @param columns The number of columns in the tilemap.
 * @param rows The number of rows in the tilemap.
 * @param data Pointer to an array of tile indices.
 * @param texturePath The file path to the tile atlas texture.
 * @param tileSize The size of each tile in world units.
 * @param atlasColumns The number of columns in the tile atlas.
 * @param atlasRows The number of rows in the tile atlas.
 * @param origin The world position of the tilemap's center.
 */
static Tilemap makeTilemap(int columns, int rows, const unsigned int *data,
                           const char *texturePath, float tileSize,
                           int atlasColumns, int atlasRows, Vector2 origin)
{
    Tilemap m;
    m.columns      = columns;
    m.rows         = rows;
    m.tiles.assign(data, data + columns * rows);
    m.atlas        = LoadTexture(texturePath);
    m.tileSize     = tileSize;
    m.atlasColumns = atlasColumns;
    m.atlasRows    = atlasRows;
    m.origin       = origin;

    m.left   = origin.x - (columns * tileSize) / 2.0f;
    m.right  = origin.x + (columns * tileSize) / 2.0f;
    m.top    = origin.y - (rows    * tileSize) / 2.0f;
    m.bottom = origin.y + (rows    * tileSize) / 2.0f;

    float cellW = m.atlas.width  / (float) atlasColumns;
    float cellH = m.atlas.height / (float) atlasRows;

    for (int row = 0; row < atlasRows; row++)
        for (int col = 0; col < atlasColumns; col++)
            m.areas.push_back({ col * cellW, row * cellH, cellW, cellH });

    return m;
}

/**
 * Builds a level's entities, music and sounds.
 * @param reg The registry to populate with entities and components.
 * @param ctx The game context to update with scene-specific data.
 * @param id The SceneID of the scene to load.
 * @param origin The world position of the scene's origin.
 */
void loadScene(Registry &reg, GameContext &ctx, SceneID id, Vector2 origin)
{
    const LevelDef &def = LEVELS[id];

    ctx.currentScene = id;
    ctx.nextScene    = NO_SCENE;
    ctx.bgColour     = def.bgColour;

    ctx.bgm = LoadMusicStream("assets/04 - Silent Forest.wav");
    SetMusicVolume(ctx.bgm, 0.33f);
    PlayMusicStream(ctx.bgm);
    ctx.jumpSound = LoadSound("assets/Dirt Jump.wav");

    /* ----------- MAP ----------- */
    Entity map = createInScene(reg, id);
    reg.tilemaps[map] = makeTilemap(LEVEL_WIDTH, LEVEL_HEIGHT, def.tiles,
                                    "assets/tileset.png", TILE_DIMENSION,
                                    4, 1, origin);

    /* ----------- PLAYER ----------- */
    const float sizeRatio = 48.0f / 64.0f;
    Vector2 scale = { 250.0f * sizeRatio, 250.0f };

    Entity player = createInScene(reg, id);

    reg.transforms[player]  = { { origin.x - 300.0f, origin.y - 200.0f }, scale, 0.0f };
    reg.movements[player]   = {};
    reg.physics[player]     = { { 0.0f, 0.0f }, { 0.0f, ACCELERATION_OF_GRAVITY } };
    reg.jumps[player]       = { false, 550.0f };
    reg.colliders[player]   = { { scale.x / 3.5f, scale.y / 3.0f } };
    reg.collisions[player]  = {};
    reg.sprites[player]     = { LoadTexture("assets/walk.png"), ATLAS, { 8, 6 } };
    reg.animations[player]  = { PLAYER_ATLAS };
    reg.kinds[player]       = { PLAYER };
    reg.players[player]     = {};
    reg.cameraFollows[player] = {};

    // Only levels that lead somewhere get a FallExit
    if (def.fallsTo != NO_SCENE)
        reg.fallExits[player] = { END_GAME_THRESHOLD, def.fallsTo };

    // Start the camera on the player (was done in switchToScene)
    ctx.camera.target = reg.transforms[player].position;
}

/**
 * Frees the textures and audio and destroys every entity from loadScene.
 * @param reg The registry containing the entities and components.
 * @param ctx The game context containing the current scene information.
 */
void unloadScene(Registry &reg, GameContext &ctx)
{
    std::vector<Entity> toDestroy;
    for (auto &[e, owner] : reg.sceneOwners)
        if (owner.id == ctx.currentScene) toDestroy.push_back(e);

    for (Entity e : toDestroy)
    {
        auto sIt = reg.sprites.find(e);
        if (sIt != reg.sprites.end()) UnloadTexture(sIt->second.texture);

        auto mIt = reg.tilemaps.find(e);
        if (mIt != reg.tilemaps.end()) UnloadTexture(mIt->second.atlas);

        reg.destroy(e);
    }

    UnloadMusicStream(ctx.bgm);
    ctx.bgm = {};
    UnloadSound(ctx.jumpSound);
    ctx.jumpSound = {};
}