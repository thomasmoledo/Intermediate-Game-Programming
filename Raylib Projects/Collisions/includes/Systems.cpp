#include "Systems.h"

constexpr float PLAYER_EYE_HEIGHT = 0.65f;
constexpr float WORLD_HALF_EXTENT = 31.0f;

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
 * Calculates the axis-aligned bounding box (AABB) for a given transform.
 * @param transform The Transform3D component of the entity.
 * @return The calculated bounding box.
 */
static BoundingBox getBounds(const Transform3D &transform)
{
    Vector3 halfScale = Vector3Scale(transform.scale, 0.5f);
    return {
        Vector3Subtract(transform.position, halfScale),
        Vector3Add(transform.position, halfScale)
    };
}

/**
 * Checks if two bounding boxes overlap.
 * @param a The first bounding box.
 * @param b The second bounding box.
 * @return True if the boxes overlap, false otherwise.
 */
static bool overlaps(const BoundingBox &a, const BoundingBox &b)
{
    return a.min.x < b.max.x && a.max.x > b.min.x &&
           a.min.y < b.max.y && a.max.y > b.min.y &&
           a.min.z < b.max.z && a.max.z > b.min.z;
}

static bool collidesWithWorld(const Registry &reg, const Transform3D &playerTransform)
{
    const BoundingBox playerBounds = getBounds(playerTransform);

    for (const auto &[e, collider] : reg.colliders)
    {
        (void)collider;
        const auto transform = reg.transforms.find(e);
        if (transform != reg.transforms.end() &&
            overlaps(playerBounds, getBounds(transform->second)))
        {
            return true;
        }
    }

    return false;
}

static bool collidesHorizontally(
    const Registry &reg,
    const Transform3D &playerTransform,
    const Vector3 &previousPosition
)
{
    const BoundingBox playerBounds = getBounds(playerTransform);
    const float previousBottom =
        previousPosition.y - playerTransform.scale.y * 0.5f;

    for (const auto &[e, collider] : reg.colliders)
    {
        (void)collider;
        const auto transform = reg.transforms.find(e);
        if (transform == reg.transforms.end()) continue;

        const BoundingBox obstacleBounds = getBounds(transform->second);
        const bool overlapsVertically =
            playerBounds.min.y < obstacleBounds.max.y &&
            playerBounds.max.y > obstacleBounds.min.y;
        const bool wasAboveObstacle =
            previousBottom >= obstacleBounds.max.y - 0.01f;

        if (!overlapsVertically || wasAboveObstacle) continue;

        const bool overlapsHorizontally =
            playerBounds.min.x < obstacleBounds.max.x &&
            playerBounds.max.x > obstacleBounds.min.x &&
            playerBounds.min.z < obstacleBounds.max.z &&
            playerBounds.max.z > obstacleBounds.min.z;

        if (overlapsHorizontally) return true;
    }

    return false;
}

static void resolveVerticalCollision(
    Registry &reg,
    Transform3D &playerTransform,
    Player &player
)
{
    const float halfHeight = playerTransform.scale.y * 0.5f;

    if (playerTransform.position.y - halfHeight <= 0.0f &&
        player.velocity.y <= 0.0f)
    {
        playerTransform.position.y = halfHeight;
        player.velocity.y = 0.0f;
        player.isGrounded = true;
        return;
    }

    for (const auto &[e, collider] : reg.colliders)
    {
        (void)collider;
        const auto transform = reg.transforms.find(e);
        if (transform == reg.transforms.end()) continue;

        const BoundingBox playerBounds = getBounds(playerTransform);
        const BoundingBox obstacleBounds = getBounds(transform->second);
        if (!overlaps(playerBounds, obstacleBounds)) continue;

        if (player.velocity.y > 0.0f)
        {
            playerTransform.position.y =
                obstacleBounds.min.y - halfHeight;
            player.velocity.y = 0.0f;
        }
        else
        {
            playerTransform.position.y =
                obstacleBounds.max.y + halfHeight;
            player.velocity.y = 0.0f;
            player.isGrounded = true;
        }
        break;
    }
}

/**
 * Handles input.
 * @param reg The registry containing entity data.
 * @param ctx The game context.
 */
void inputSystem(Registry &reg, GameContext &ctx)
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) ctx.status = TERMINATED;

    if (IsKeyPressed(KEY_SPACE))
    {
        for (auto &[e, player] : reg.players)
            player.jumpRequested = true;
    }
}

/**
 * Updates the first-person camera and synchronizes the player with its horizontal movement.
 * @param reg The registry containing entity data.
 * @param ctx The game context containing the camera.
 */
void cameraSystem(Registry &reg, GameContext &ctx)
{
    UpdateCamera(&ctx.camera, CAMERA_FIRST_PERSON);

    for (auto &[e, player] : reg.players)
    {
        auto transform = reg.transforms.find(e);
        if (transform == reg.transforms.end()) continue;

        Transform3D &playerTransform = transform->second;
        player.previousPosition = playerTransform.position;
        playerTransform.position.x = ctx.camera.position.x;
        playerTransform.position.z = ctx.camera.position.z;
    }
}

/**
 * Applies player gravity and jumping.
 * @param reg The registry containing entity data.
 * @param deltaTime The time elapsed since the last update.
 */
void movementSystem(Registry &reg, float deltaTime)
{
    for (auto &[e, player] : reg.players)
    {
        auto transform = reg.transforms.find(e);
        if (transform == reg.transforms.end()) continue;

        Transform3D &playerTransform = transform->second;

        if (player.jumpRequested && player.isGrounded)
        {
            player.velocity.y = player.jumpPower;
            player.isGrounded = false;
        }
        player.jumpRequested = false;

        player.velocity.y -= player.gravity * deltaTime;

        playerTransform.position.y += player.velocity.y * deltaTime;
    }
}

/**
 * Resolves player collisions with objects and world boundaries.
 * @param reg The registry containing entity data.
 */
void collisionSystem(Registry &reg)
{
    for (auto &[e, player] : reg.players)
    {
        auto transform = reg.transforms.find(e);
        if (transform == reg.transforms.end()) continue;
        Transform3D &playerTransform = transform->second;

        if (collidesHorizontally(reg, playerTransform, player.previousPosition))
            playerTransform.position.x = player.previousPosition.x;

        if (collidesHorizontally(reg, playerTransform, player.previousPosition))
            playerTransform.position.z = player.previousPosition.z;

        player.isGrounded = false;
        resolveVerticalCollision(reg, playerTransform, player);

        const float halfWidth = playerTransform.scale.x * 0.5f;
        const float halfDepth = playerTransform.scale.z * 0.5f;
        playerTransform.position.x =
            Clamp(playerTransform.position.x, -WORLD_HALF_EXTENT + halfWidth,
                  WORLD_HALF_EXTENT - halfWidth);
        playerTransform.position.z =
            Clamp(playerTransform.position.z, -WORLD_HALF_EXTENT + halfDepth,
                  WORLD_HALF_EXTENT - halfDepth);
    }
}

/**
 * Moves the camera to the collision-corrected player position.
 * @param reg The registry containing entity data.
 * @param ctx The game context containing the camera.
 */
void followCameraSystem(Registry &reg, GameContext &ctx)
{
    for (const auto &[e, player] : reg.players)
    {
        (void)player;
        const auto transform = reg.transforms.find(e);
        if (transform == reg.transforms.end()) continue;

        const Vector3 cameraForward = GetCameraForward(&ctx.camera);
        ctx.camera.position =
            Vector3Add(transform->second.position, (Vector3){ 0.0f, PLAYER_EYE_HEIGHT, 0.0f });
        ctx.camera.target = Vector3Add(ctx.camera.position, cameraForward);
        break;
    }
}

/**
 * Renders all sprites in the registry.
 * @param reg The registry containing entity data.
 * @param origin The world position of the scene's origin.
 */
void renderSystem(Registry &reg, const Vector3 &origin)
{
    for (auto &[e, transform] : reg.transforms)
        {
            if (reg.players.find(e) != reg.players.end()) continue;

            auto tIter = reg.transforms.find(e);
            if (tIter == reg.transforms.end()) continue;
            const Transform3D &t = tIter->second;

            auto pIter = reg.planes.find(e);
            if (pIter != reg.planes.end())
            {
                Plane &p = pIter->second;
                DrawModel(p.groundModel, (Vector3){ 0.0f, 0.0f, 0.0f }, 1.0f, WHITE);
            }

            else
            {
                DrawCube(t.position, t.scale.x, t.scale.y, t.scale.z, t.color);
                DrawCubeWires(t.position, t.scale.x, t.scale.y, t.scale.z, BLACK);
            }
        }
        
}

/**
 * Generates a checkered floor plane for each entity with a Plane component.
 * @param reg The registry containing entity data.
 * @param color1 The first color for the checkered pattern.
 * @param color2 The second color for the checkered pattern.
 */
void genCheckedFloor(Registry &reg, Color color1, Color color2)
{
    for (auto &[e, plane] : reg.planes)
    {
        auto tIter = reg.transforms.find(e);
        if (tIter == reg.transforms.end()) continue;
        const Transform3D &t = tIter->second;
        auto pIter = reg.planes.find(e);
        if (pIter == reg.planes.end()) continue;
        Plane &p = pIter->second;

        // 1. Generate a procedural checked image and convert it to a GPU texture
        Image checkedImg = GenImageChecked(512, 512, 16, 16, color1, color2);
        p.checkedTex = LoadTextureFromImage(checkedImg);
        UnloadImage(checkedImg);

        // 2. Create a 3D plane mesh and convert it to a Model
        p.planeMesh = GenMeshPlane(t.scale.x, t.scale.y, 1, 1);
        p.groundModel = LoadModelFromMesh(p.planeMesh);

        // 3. Assign the checkered texture to the model's diffuse material map
        p.groundModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = p.checkedTex;
    }
};