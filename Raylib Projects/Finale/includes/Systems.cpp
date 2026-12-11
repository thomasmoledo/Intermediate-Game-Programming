#include "Systems.h"
#include <cmath>

constexpr float Y_COLLISION_THRESHOLD = 0.5f;

// =====================================================================
// Helpers
// =====================================================================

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
 * Finds the tilemap associated with the registry.
 * @param reg The registry containing tilemap data.
 * @return A pointer to the tilemap, or nullptr if none is found.
 */
static Tilemap *findMap(Registry &reg)
{
    return reg.tilemaps.empty() ? nullptr : &reg.tilemaps.begin()->second;
}

/**
 * Checks if two entities are colliding.
 * @param reg The registry containing entity data.
 * @param a The first entity.
 * @param b The second entity.
 * @return True if the entities are colliding, false otherwise.
 */
bool isColliding(const Registry &reg, Entity a, Entity b)
{
    if (a == b || !isActive(reg, b)) return false;

    auto taIt = reg.transforms.find(a), tbIt = reg.transforms.find(b);
    auto caIt = reg.colliders.find(a),  cbIt = reg.colliders.find(b);
    if (taIt == reg.transforms.end() || tbIt == reg.transforms.end() ||
        caIt == reg.colliders.end()  || cbIt == reg.colliders.end())
        return false;

    const Transform2D &ta = taIt->second, &tb = tbIt->second;
    const Collider    &ca = caIt->second, &cb = cbIt->second;

    float xDistance = std::fabs(ta.position.x - tb.position.x)
                      - (ca.dimensions.x + cb.dimensions.x) / 2.0f;
    float yDistance = std::fabs(ta.position.y - tb.position.y)
                      - (ca.dimensions.y + cb.dimensions.y) / 2.0f;

    return xDistance < 0.0f && yDistance < 0.0f;
}

/**
 * Checks if a given position is within a solid tile in the tilemap.
 * @param map The tilemap to check against.
 * @param position The position to check.
 * @param xOverlap Pointer to store the horizontal overlap value.
 * @param yOverlap Pointer to store the vertical overlap value.
 * @return True if the position is within a solid tile, false otherwise.
 */
bool isSolidTileAt(const Tilemap &map, Vector2 position, float *xOverlap, float *yOverlap)
{
    *xOverlap = 0.0f;
    *yOverlap = 0.0f;

    if (position.x < map.left || position.x > map.right ||
        position.y < map.top  || position.y > map.bottom)
        return false;

    int tileX = (int) std::floor((position.x - map.left) / map.tileSize);
    int tileY = (int) std::floor((position.y - map.top)  / map.tileSize);

    if (tileX < 0 || tileX >= map.columns || tileY < 0 || tileY >= map.rows)
        return false;

    if (map.tiles[tileY * map.columns + tileX] == 0) return false;

    float centreX = map.left + tileX * map.tileSize + map.tileSize / 2.0f;
    float centreY = map.top  + tileY * map.tileSize + map.tileSize / 2.0f;

    // How far the probe has sunk into the tile on each axis
    *xOverlap = std::fmax(0.0f, map.tileSize / 2.0f - std::fabs(position.x - centreX));
    *yOverlap = std::fmax(0.0f, map.tileSize / 2.0f - std::fabs(position.y - centreY));

    return true;
}

// =====================================================================
// Collision resolution (was Entity::checkCollisionX/Y)
// =====================================================================

/**
 * Resolves vertical collisions for an entity against other entities in the registry.
 * @param reg The registry containing entity data.
 * @param e The entity to check for collisions.
 */
static void collideEntitiesY(Registry &reg, Entity e)
{
    Transform2D    &t  = reg.transforms.at(e);
    Physics        &p  = reg.physics.at(e);
    const Collider &c  = reg.colliders.at(e);
    CollisionState &cs = reg.collisions.at(e);

    for (auto &[other, ot] : reg.transforms)
    {
        if (!isColliding(reg, e, other)) continue;
        const Collider &oc = reg.colliders.at(other);

        float yDistance = std::fabs(t.position.y - ot.position.y);
        float yOverlap  = std::fabs(yDistance - c.dimensions.y / 2.0f - oc.dimensions.y / 2.0f);

        if (p.velocity.y > 0.0f)
        {
            t.position.y -= yOverlap;
            p.velocity.y  = 0.0f;
            cs.bottom     = true;
        }
        else if (p.velocity.y < 0.0f)
        {
            t.position.y += yOverlap;
            p.velocity.y  = 0.0f;
            cs.top        = true;

            // Hitting a block from below deactivates it
            auto kIt = reg.kinds.find(other);
            if (kIt != reg.kinds.end() && kIt->second.type == BLOCK)
                reg.inactive[other] = {};
        }
    }
}

/**
 * Resolves horizontal collisions for an entity against other entities in the registry.
 * @param reg The registry containing entity data.
 * @param e The entity to check for collisions.
 */
static void collideEntitiesX(Registry &reg, Entity e)
{
    Transform2D    &t  = reg.transforms.at(e);
    Physics        &p  = reg.physics.at(e);
    const Collider &c  = reg.colliders.at(e);
    CollisionState &cs = reg.collisions.at(e);

    for (auto &[other, ot] : reg.transforms)
    {
        if (!isColliding(reg, e, other)) continue;
        const Collider &oc = reg.colliders.at(other);

        // Standing on a platform leaves a sliver of vertical overlap; ignore
        // X collisions unless the Y overlap is significant.
        float yDistance = std::fabs(t.position.y - ot.position.y);
        float yOverlap  = std::fabs(yDistance - c.dimensions.y / 2.0f - oc.dimensions.y / 2.0f);
        if (yOverlap < Y_COLLISION_THRESHOLD) continue;

        float xDistance = std::fabs(t.position.x - ot.position.x);
        float xOverlap  = std::fabs(xDistance - c.dimensions.x / 2.0f - oc.dimensions.x / 2.0f);

        if (p.velocity.x > 0.0f)
        {
            t.position.x -= xOverlap;
            p.velocity.x  = 0.0f;
            cs.right      = true;
        }
        else if (p.velocity.x < 0.0f)
        {
            t.position.x += xOverlap;
            p.velocity.x  = 0.0f;
            cs.left       = true;
        }
    }
}

/**
 * Resolves vertical collisions for an entity against the tilemap.
 * @param t The Transform2D component of the entity.
 * @param p The Physics component of the entity.
 * @param c The Collider component of the entity.
 * @param cs The CollisionState component of the entity.
 * @param map Pointer to the Tilemap component, or nullptr if none exists.
 */
static void collideMapY(Transform2D &t, Physics &p, const Collider &c,
                        CollisionState &cs, const Tilemap *map)
{
    if (map == nullptr) return;

    float hw = c.dimensions.x / 2.0f, hh = c.dimensions.y / 2.0f;

    Vector2 topCentre    = { t.position.x,      t.position.y - hh };
    Vector2 topLeft      = { t.position.x - hw, t.position.y - hh };
    Vector2 topRight     = { t.position.x + hw, t.position.y - hh };
    Vector2 bottomCentre = { t.position.x,      t.position.y + hh };
    Vector2 bottomLeft   = { t.position.x - hw, t.position.y + hh };
    Vector2 bottomRight  = { t.position.x + hw, t.position.y + hh };

    float xOverlap = 0.0f, yOverlap = 0.0f;

    // Ceiling
    if ((isSolidTileAt(*map, topCentre, &xOverlap, &yOverlap) ||
         isSolidTileAt(*map, topLeft,   &xOverlap, &yOverlap) ||
         isSolidTileAt(*map, topRight,  &xOverlap, &yOverlap)) &&
        p.velocity.y < 0.0f)
    {
        t.position.y += yOverlap;
        p.velocity.y  = 0.0f;
        cs.top        = true;
    }

    // Floor
    if ((isSolidTileAt(*map, bottomCentre, &xOverlap, &yOverlap) ||
         isSolidTileAt(*map, bottomLeft,   &xOverlap, &yOverlap) ||
         isSolidTileAt(*map, bottomRight,  &xOverlap, &yOverlap)) &&
        p.velocity.y > 0.0f)
    {
        t.position.y -= yOverlap;
        p.velocity.y  = 0.0f;
        cs.bottom     = true;
    }
}

/**
 * Resolves horizontal collisions for an entity against the tilemap.
 * @param t The Transform2D component of the entity.
 * @param p The Physics component of the entity.
 * @param c The Collider component of the entity.
 * @param cs The CollisionState component of the entity.
 * @param map Pointer to the Tilemap component, or nullptr if none exists.
 */
static void collideMapX(Transform2D &t, Physics &p, const Collider &c,
                        CollisionState &cs, const Tilemap *map)
{
    if (map == nullptr) return;

    Vector2 leftProbe  = { t.position.x - c.dimensions.x / 2.0f, t.position.y };
    Vector2 rightProbe = { t.position.x + c.dimensions.x / 2.0f, t.position.y };

    float xOverlap = 0.0f, yOverlap = 0.0f;

    if (isSolidTileAt(*map, rightProbe, &xOverlap, &yOverlap) &&
        p.velocity.x > 0.0f && yOverlap >= 0.5f)
    {
        t.position.x -= xOverlap * 1.01f;
        p.velocity.x  = 0.0f;
        cs.right      = true;
    }

    if (isSolidTileAt(*map, leftProbe, &xOverlap, &yOverlap) &&
        p.velocity.x < 0.0f && yOverlap >= 0.5f)
    {
        t.position.x += xOverlap * 1.01f;
        p.velocity.x  = 0.0f;
        cs.left       = true;
    }
}

// =====================================================================
// Input and AI
// =====================================================================

/**
 * Handles input for player entities.
 * @param reg The registry containing entity data.
 * @param ctx The game context.
 */
void inputSystem(Registry &reg, GameContext &ctx)
{
    for (auto &[e, tag] : reg.players)
    {
        auto mIt = reg.movements.find(e);
        if (mIt == reg.movements.end()) continue;
        Movement &mov = mIt->second;

        mov.direction = { 0.0f, 0.0f };

        if      (IsKeyDown(KEY_A)) { mov.direction.x = -1; mov.facing = LEFT;  }
        else if (IsKeyDown(KEY_D)) { mov.direction.x =  1; mov.facing = RIGHT; }

        auto cIt = reg.collisions.find(e);
        auto jIt = reg.jumps.find(e);
        if (IsKeyPressed(KEY_W) && cIt != reg.collisions.end() &&
            jIt != reg.jumps.end() && cIt->second.bottom)
        {
            jIt->second.requested = true;
            PlaySound(ctx.jumpSound);
        }

        if (GetLength(mov.direction) > 1.0f) Normalise(&mov.direction);
    }

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) ctx.status = TERMINATED;
}

/**
 * Handles AI logic for non-player entities.
 * @param reg The registry containing entity data.
 */
void aiSystem(Registry &reg)
{
    // Followers chase the first player-controlled entity
    const Transform2D *target = nullptr;
    if (!reg.players.empty())
    {
        auto it = reg.transforms.find(reg.players.begin()->first);
        if (it != reg.transforms.end()) target = &it->second;
    }

    for (auto &[e, ai] : reg.ais)
    {
        if (!isActive(reg, e)) continue;

        auto mIt = reg.movements.find(e);
        auto tIt = reg.transforms.find(e);
        if (mIt == reg.movements.end() || tIt == reg.transforms.end()) continue;
        Movement &mov = mIt->second;

        switch (ai.type)
        {
        case WANDERER:
            mov.direction.x = -1;
            mov.facing      = LEFT;
            break;

        case FOLLOWER:
            if (target == nullptr) break;

            if (ai.state == IDLE)
            {
                if (Vector2Distance(tIt->second.position, target->position) < 250.0f)
                    ai.state = WALKING;
            }
            else if (ai.state == WALKING)
            {
                bool goLeft     = tIt->second.position.x > target->position.x;
                mov.direction.x = goLeft ? -1.0f : 1.0f;
                mov.facing      = goLeft ? LEFT : RIGHT;
            }
            break;

        default:
            break;
        }
    }
}

// =====================================================================
// Simulation
// =====================================================================

/**
 * Handles the physics for all entities in the registry.
 * @param reg The registry containing entity data.
 * @param dt The time delta for the update step.
 */
void physicsSystem(Registry &reg, float dt)
{
    Tilemap *map = findMap(reg);

    for (auto &[e, p] : reg.physics)
    {
        if (!isActive(reg, e)) continue;

        auto tIt = reg.transforms.find(e);
        auto mIt = reg.movements.find(e);
        auto cIt = reg.colliders.find(e);
        auto sIt = reg.collisions.find(e);
        if (tIt == reg.transforms.end() || mIt == reg.movements.end() ||
            cIt == reg.colliders.end()  || sIt == reg.collisions.end())
            continue;

        Transform2D    &t   = tIt->second;
        const Movement &mov = mIt->second;
        const Collider &col = cIt->second;
        CollisionState &cs  = sIt->second;

        cs = CollisionState{};   // reset flags each step

        p.velocity.x  = mov.direction.x * mov.speed;
        p.velocity.x += p.acceleration.x * dt;
        p.velocity.y += p.acceleration.y * dt;

        // Player Jump if requested
        auto jIt = reg.jumps.find(e);
        if (jIt != reg.jumps.end() && jIt->second.requested)
        {
            jIt->second.requested = false;
            p.velocity.y -= jIt->second.power;
        }

        // Update position and check for collisions
        t.position.y += p.velocity.y * dt;
        collideEntitiesY(reg, e);
        collideMapY(t, p, col, cs, map);

        t.position.x += p.velocity.x * dt;
        collideEntitiesX(reg, e);
        collideMapX(t, p, col, cs, map);
    }
}

/**
 * Handles animation updates for all entities in the registry.
 * @param reg The registry containing entity data.
 * @param dt The time delta for the update step.
 */
void animationSystem(Registry &reg, float dt)
{
    for (auto &[e, anim] : reg.animations)
    {
        if (!isActive(reg, e)) continue;

        auto sIt = reg.sprites.find(e);
        auto mIt = reg.movements.find(e);
        if (sIt == reg.sprites.end() || mIt == reg.movements.end()) continue;

        if (sIt->second.type != ATLAS) continue;
        if (GetLength(mIt->second.direction) == 0.0f) continue;

        // Entities with collision state only animate while grounded
        auto cIt = reg.collisions.find(e);
        if (cIt != reg.collisions.end() && !cIt->second.bottom) continue;

        const auto &frames = anim.atlas.at(mIt->second.facing);
        if (frames.empty()) continue;

        anim.time += dt;
        if (anim.time >= 1.0f / anim.frameSpeed)
        {
            anim.time = 0.0f;
            anim.currentFrame = (anim.currentFrame + 1) % static_cast<int>(frames.size());
        }
    }
}

/**
 * Handles scene transitions.
 * @param reg The registry containing entity data.
 * @param ctx The game context.
 */
void sceneSystem(Registry &reg, GameContext &ctx)
{
    for (auto &[e, exit] : reg.fallExits)
    {
        auto tIt = reg.transforms.find(e);
        if (tIt == reg.transforms.end()) continue;

        if (tIt->second.position.y > exit.thresholdY) ctx.nextScene = exit.next;
    }
}

/**
 * Handles camera following logic.
 * @param reg The registry containing entity data.
 * @param ctx The game context.
 * @param originY The Y-coordinate of the camera origin.
 */
void cameraSystem(Registry &reg, GameContext &ctx, float originY)
{
    for (auto &[e, tag] : reg.cameraFollows)
    {
        auto tIt = reg.transforms.find(e);
        if (tIt == reg.transforms.end()) continue;

        ctx.cameraTarget  = { tIt->second.position.x, originY };
        ctx.lightPosition = tIt->second.position;
        panCamera(&ctx.camera, &ctx.cameraTarget);
    }
}

// =====================================================================
// Screen effects (was the Effects class)
// =====================================================================

/**
 * Creates a screen effect with the specified parameters.
 * @param reg The registry to create the entity in.
 * @param origin The origin point for the screen effect.
 * @param windowWidth The width of the window.
 * @param windowHeight The height of the window.
 * @return The created entity.
 */
Entity makeScreenEffect(Registry &reg, Vector2 origin, float windowWidth, float windowHeight)
{
    Entity e = reg.create();

    reg.effectStates[e] = {};
    reg.overlays[e]     = { EFFECT_SOLID,
                            { windowWidth, windowHeight },
                            { windowWidth, windowHeight } };
    reg.anchors[e]      = { origin, { 0.0f, 0.0f } };

    return e;
}

/**
 * Starts a screen effect.
 * @param reg The registry containing entity data.
 * @param e The entity for which to start the effect.
 * @param type The type of effect to start.
 */
void startEffect(Registry &reg, Entity e, EffectType type)
{
    EffectState &state   = reg.effectStates.at(e);
    Overlay     &overlay = reg.overlays.at(e);

    state.current = type;

    switch (type)
    {
    case FADEIN:  overlay.alpha = EFFECT_SOLID;    break;
    case FADEOUT: overlay.alpha = EFFECT_CLEAR;    break;
    case SHRINK:  overlay.size  = overlay.maxSize; break;
    case GROW:    overlay.size  = { 0.0f, 0.0f };  break;
    default: break;
    }
}

/**
 * Updates the screen effect.
 * @param reg The registry containing entity data.
 * @param dt The time delta for the update step.
 */
void effectUpdateSystem(Registry &reg, float dt)
{
    for (auto &[e, state] : reg.effectStates)
    {
        auto oIt = reg.overlays.find(e);
        if (oIt == reg.overlays.end()) continue;
        Overlay &o = oIt->second;

        float diagonalRatio = o.maxSize.y / o.maxSize.x;
        float growth        = state.speed * dt * EFFECT_SIZE_SPEED_MULTIPLIER;

        switch (state.current)
        {
        case FADEIN:
            o.alpha -= state.speed * dt;
            if (o.alpha <= EFFECT_CLEAR) { o.alpha = EFFECT_CLEAR; state.current = NONE; }
            break;

        case FADEOUT:
            o.alpha += state.speed * dt;
            if (o.alpha >= EFFECT_SOLID) { o.alpha = EFFECT_SOLID; state.current = NONE; }
            break;

        case SHRINK:
            o.size.y -= growth * diagonalRatio;
            o.size.x -= growth;
            if (o.size.y <= 0.0f || o.size.x <= 0.0f)
            {
                o.size = { 0.0f, 0.0f };
                state.current = NONE;
            }
            break;

        case GROW:
            o.size.y += growth * diagonalRatio;
            o.size.x += growth;
            if (o.size.y >= o.maxSize.y || o.size.x >= o.maxSize.x)
            {
                o.size = o.maxSize;
                state.current = NONE;
            }
            break;

        default: break;
        }
    }
}

// =====================================================================
// Rendering
// =====================================================================

/**
 * Renders all sprites in the registry.
 * @param reg The registry containing entity data.
 */
void renderSystem(Registry &reg)
{
    for (auto &[e, sprite] : reg.sprites)
    {
        if (!isActive(reg, e)) continue;

        auto tIt = reg.transforms.find(e);
        if (tIt == reg.transforms.end()) continue;
        const Transform2D &t = tIt->second;

        Rectangle src;

        if (sprite.type == ATLAS)
        {
            auto aIt = reg.animations.find(e);
            auto mIt = reg.movements.find(e);
            if (aIt == reg.animations.end() || mIt == reg.movements.end()) continue;

            const Animation &anim = aIt->second;
            int frame = anim.atlas.at(mIt->second.facing)[anim.currentFrame];

            // sheetDimensions: x = columns, y = rows; getUVRectangle wants (rows, cols)
            src = getUVRectangle(&sprite.texture, frame,
                                 (int) sprite.sheetDimensions.y,
                                 (int) sprite.sheetDimensions.x);
        }
        else
        {
            src = { 0.0f, 0.0f,
                    static_cast<float>(sprite.texture.width),
                    static_cast<float>(sprite.texture.height) };
        }

        Rectangle dst    = { t.position.x, t.position.y, t.scale.x, t.scale.y };
        Vector2   origin = { t.scale.x / 2.0f, t.scale.y / 2.0f };

        DrawTexturePro(sprite.texture, src, dst, origin, t.angle, WHITE);
    }
}

/**
 * Renders all tilemaps in the registry.
 * @param reg The registry containing entity data.
 */
void tilemapRenderSystem(Registry &reg)
{
    for (auto &[e, map] : reg.tilemaps)
    {
        for (int row = 0; row < map.rows; row++)
        {
            for (int col = 0; col < map.columns; col++)
            {
                unsigned int tile = map.tiles[row * map.columns + col];
                if (tile == 0) continue;   // 0 = empty

                Rectangle dst = { map.left + col * map.tileSize,
                                  map.top  + row * map.tileSize,
                                  map.tileSize, map.tileSize };

                DrawTexturePro(map.atlas, map.areas[tile - 1], dst,
                               { 0.0f, 0.0f }, 0.0f, WHITE);
            }
        }
    }
}

/**
 * Renders all screen effects in the registry.
 * @param reg The registry containing entity data.
 */
void effectRenderSystem(Registry &reg)
{
    for (auto &[e, state] : reg.effectStates)
    {
        if (state.current == NONE) continue;

        auto oIt = reg.overlays.find(e);
        auto aIt = reg.anchors.find(e);
        if (oIt == reg.overlays.end() || aIt == reg.anchors.end()) continue;

        const Overlay    &o = oIt->second;
        const ViewAnchor &a = aIt->second;

        float left = a.viewOffset.x - o.size.x / 2.0f;
        float top  = a.origin.y     - o.size.y / 2.0f;

        DrawRectangle((int) left, (int) top, (int) o.size.x, (int) o.size.y,
                      Fade(BLACK, o.alpha));
    }
}