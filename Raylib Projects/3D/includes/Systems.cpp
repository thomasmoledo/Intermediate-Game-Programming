#include "Systems.h"

/**
 * Checks if an entity is active.
 * @param reg The registry containing entity data.
 * @param e The entity to check.
 * @return True if the entity is active, false otherwise.
 */
static bool isActive(const Registry &reg, Entity e)
{
    return reg.inactive.find(e) == reg.inactive.end();
}

/**
 * Handles input.
 * @param reg The registry containing entity data.
 * @param ctx The game context.
 */
void inputSystem(Registry &reg, GameContext &ctx)
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) ctx.status = TERMINATED;
    if (IsKeyPressed(KEY_Z)) ctx.camera.target = (Vector3){ 0.0f, 20.0f, 0.0f };
}

/**
 * Renders all sprites in the registry.
 * @param reg The registry containing entity data.
 */
void renderSystem(Registry &reg, const Vector3 &origin)
{
    DrawGrid(100, 1.5f);
    for (auto &[e, transform] : reg.transforms)
        {
            auto tIter = reg.transforms.find(e);
            if (tIter == reg.transforms.end()) continue;
            const Transform3D &t = tIter->second;

            auto hmIter = reg.heightmaps.find(e);
            if (hmIter != reg.heightmaps.end())
            {
                const Heightmap &hm = hmIter->second;
                DrawModel(hm.model, { origin.x - 50.0f, origin.y, origin.z - 50.0f }, 1.0f, WHITE);
                continue;
            }

            DrawCube(t.position, t.scale.x, t.scale.y, t.scale.z, t.color);
            DrawCubeWires(t.position, t.scale.x, t.scale.y, t.scale.z, BLACK);
        }
}