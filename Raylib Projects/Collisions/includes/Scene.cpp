#include "Scene.h"

struct LevelDef
{
    const char  *bgColour;
};

static const LevelDef LEVELS[] = {
    { "#a4e1fd" },   // SCENE_1
};

// Individual Scene Declarations

static void loadScene1(Registry &reg, GameContext &ctx, Vector3 origin);

static Entity createInScene(Registry &reg, SceneID id)
{
    Entity e = reg.create();
    reg.sceneOwners[e] = { id };
    return e;
}

static void createPlatform(Registry &reg, Vector3 position, Vector3 scale, Color color)
{
    Entity platform = createInScene(reg, SCENE_1);
    reg.transforms[platform] = { position, scale, color };
    reg.colliders[platform] = {};
}

/**
 * Selects the appropriate scene loader based on the SceneID.
 * @param reg The registry to populate with entities and components.
 * @param ctx The game context to update with scene-specific data.
 * @param id The SceneID of the scene to load.
 * @param origin The world position of the scene's origin.
 */
static void SceneSelector(Registry &reg, GameContext &ctx, SceneID id, Vector3 origin)
{
    switch (id)
    {
        case SCENE_1:
            loadScene1(reg, ctx, origin);
            break;
        // Add more cases for additional scenes here
        default:
            break;
    }
}

/**
 * Builds a level's entities, music and sounds.
 * @param reg The registry to populate with entities and components.
 * @param ctx The game context to update with scene-specific data.
 * @param id The SceneID of the scene to load.
 * @param origin The world position of the scene's origin.
 */
void loadScene(Registry &reg, GameContext &ctx, SceneID id, Vector3 origin)
{
    const LevelDef &def = LEVELS[id];

    ctx.currentScene = id;
    ctx.nextScene    = NO_SCENE;
    ctx.bgColour     = def.bgColour;

    ctx.bgm = LoadMusicStream("assets/Once We Part Ways.mp3");
    SetMusicVolume(ctx.bgm, 0.33f);
    PlayMusicStream(ctx.bgm);

    SceneSelector(reg, ctx, id, origin);
}

/**
 * Frees the textures and audio and destroys every entity from loadScene.
 * @param reg The registry containing the entities and components.
 * @param ctx The game context containing the current scene information.
 */
void unloadScene(Registry &reg, GameContext &ctx)
{
    std::vector<Entity> toDestroy;
    for (const auto &[e, owner] : reg.sceneOwners)
        if (owner.id == ctx.currentScene) toDestroy.push_back(e);

    for (Entity e : toDestroy)
    {
        auto pIter = reg.planes.find(e);
        if (pIter != reg.planes.end())
        {
            Plane &p = pIter->second;
            UnloadModel(p.groundModel);
            UnloadTexture(p.checkedTex);
        }
        reg.destroy(e);
    }

    UnloadMusicStream(ctx.bgm);
    ctx.bgm = {};
}

/**
 * Creates entities for SCENE_1.
 * @param reg The registry to populate with entities and components.
 * @param ctx The game context to update with scene-specific data.
 * @param origin The world position of the scene's origin.
 */
static void loadScene1(Registry &reg, GameContext &ctx, Vector3 origin)
{
    // Create a checkered floor plane
    Entity plane = createInScene(reg, SCENE_1);
    reg.planes[plane] = {};
    reg.transforms[plane] = { origin, (Vector3){ 64.0f, 64.0f, 1.0f }, ColorFromHex("#ffffff") };
    genCheckedFloor(reg, DARKGRAY, LIGHTGRAY);

    // Create platforms for the player to jump on
    createPlatform(reg, { 0.0f, 0.25f, 5.0f }, { 4.0f, 0.5f, 3.0f }, SKYBLUE);
    createPlatform(reg, { 2.0f, 0.75f, 9.0f }, { 3.0f, 1.5f, 3.0f }, BLUE);
    createPlatform(reg, { -2.0f, 1.25f, 13.0f }, { 3.0f, 2.5f, 3.0f }, PURPLE);
    createPlatform(reg, { 1.0f, 1.75f, 17.0f }, { 4.0f, 3.5f, 3.0f }, ORANGE);
    createPlatform(reg, { -1.0f, 2.25f, 21.0f }, { 3.0f, 4.5f, 3.0f }, RED);
    createPlatform(reg, { 0.0f, 2.75f, 25.0f }, { 5.0f, 5.5f, 4.0f }, GREEN);
    createPlatform(reg, { 0.0f, 3.25f, 29.0f }, { 6.0f, 6.5f, 4.0f }, GOLD);

    // Create a player entity
    Entity player = createInScene(reg, SCENE_1);
    reg.transforms[player] = { (Vector3){ 0.0f, 1.0f, 0.0f }, (Vector3){ 1.0f, 2.0f, 1.0f }, ColorFromHex("#ffffff") };
    reg.players[player] = { 10.0f, 24.0f, {}, {}, true, false };
}
