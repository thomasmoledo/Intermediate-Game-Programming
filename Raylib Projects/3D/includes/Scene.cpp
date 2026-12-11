#include "Scene.h"

// Per-level data. Indexed by SceneID.
struct LevelDef
{
    const char  *bgColour;
};

static const LevelDef LEVELS[] = {
    { "#a4e1fd" },   // SCENE_1
};

static Entity createInScene(Registry &reg, SceneID id)
{
    Entity e = reg.create();
    reg.sceneOwners[e] = { id };
    return e;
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

    // Heightmap
    Entity heightmap = createInScene(reg, id);

    reg.transforms[heightmap] = { origin, {50.0f, 10.0f, 50.0f}, ColorFromHex("#ffffff") };

    Image     img   = LoadImage("assets/heightmap.png");
    Texture2D tex   = LoadTextureFromImage(img);
    Mesh      mesh  = GenMeshHeightmap(img, reg.transforms[heightmap].scale);
    Model     model = LoadModelFromMesh(mesh);
    model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = tex;

    reg.heightmaps[heightmap] = { img, tex, mesh, model };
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
        auto hmIter = reg.heightmaps.find(e);
        if (hmIter != reg.heightmaps.end())
        {
            Heightmap &hm = hmIter->second;
            UnloadImage(hm.image);
            UnloadModel(hm.model);
        }

        reg.destroy(e);
    }

    UnloadMusicStream(ctx.bgm);
    ctx.bgm = {};
}