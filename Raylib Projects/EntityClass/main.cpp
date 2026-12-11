#include "includes/Systems.h"

// ---- Constants ----
constexpr int SCREEN_WIDTH  = 1600 / 2,
              SCREEN_HEIGHT = 900 / 2,
              FPS           = 120,
              SIZE          = 500 / 2;

constexpr float SIZE_RATIO = 48.0f / 64.0f;

constexpr char    BG_COLOUR[] = "#404F59";
constexpr Vector2 ORIGIN      = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 },
                  BASE_SIZE   = { static_cast<float>(SIZE) * SIZE_RATIO,
                                  static_cast<float>(SIZE) },
                  SPRITESHEET_DIMENSIONS = { 8, 6 };

constexpr TextureType TEXTURE_TYPE = ATLAS;

const std::map<Direction, std::vector<int>> ANIMATION_ATLAS = {
    {DOWN,  {  0,  1,  2,  3,  4,  5,  6,  7 }},
    {LEFT,  {  8,  9, 10, 11, 12, 13, 14, 15 }},
    {UP,    { 24, 25, 26, 27, 28, 29, 30, 31 }},
    {RIGHT, { 40, 41, 42, 43, 44, 45, 46, 47 }},
};

// Assets from @see https://sscary.itch.io/the-adventurer-female
constexpr char PROTAG_FILEPATH[] = "assets/walk.png";

// ---- Globals ----
AppStatus gAppStatus     = RUNNING;
float     gPreviousTicks = 0.0f;
Music     gBGM;

Registry  gRegistry;
Entity gPlayer;

// ---- Function declarations ----
void initialise();
void processInput();
void update();
void render();
void shutdown();

// ---- Entity factory ----
Entity makePlayer()
{
    Entity e = gRegistry.create();

    gRegistry.transforms[e]  = { ORIGIN, BASE_SIZE, 0.0f };
    gRegistry.movements[e]   = {};
    gRegistry.sprites[e]     = { LoadTexture(PROTAG_FILEPATH), TEXTURE_TYPE,
                              SPRITESHEET_DIMENSIONS };
    gRegistry.animations[e]  = { ANIMATION_ATLAS };   // other fields use defaults

    return e;
}

// ---- Lifecycle ----
void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Animation / Entities");
    InitAudioDevice();

    gBGM = LoadMusicStream("assets/04 - Silent Forest.wav");
    SetMusicVolume(gBGM, 0.33f);
    PlayMusicStream(gBGM);

    gPlayer = makePlayer();

    SetTargetFPS(FPS);
}

void processInput()
{
    Movement &m = gRegistry.movements.at(gPlayer);
    m.direction = { 0.0f, 0.0f };

    if (IsKeyDown(KEY_A))      { m.direction.x = -1; m.facing = LEFT;  }
    else if (IsKeyDown(KEY_D)) { m.direction.x =  1; m.facing = RIGHT; }
    if (IsKeyDown(KEY_W))      { m.direction.y = -1; m.facing = UP;    }
    else if (IsKeyDown(KEY_S)) { m.direction.y =  1; m.facing = DOWN;  }

    // to avoid faster diagonal speed
    if (GetLength(m.direction) > 1.0f) Normalise(&m.direction);

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update()
{
    float ticks     = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    movementSystem(gRegistry, deltaTime);
    animationSystem(gRegistry, deltaTime);

    UpdateMusicStream(gBGM);
}

void render()
{
    BeginDrawing();
    ClearBackground(ColorFromHex(BG_COLOUR));

    renderSystem(gRegistry);

    EndDrawing();
}

void shutdown()
{
    for (auto &[e, s] : gRegistry.sprites) UnloadTexture(s.texture);
    for (Entity e = 0; e < gRegistry.next; ++e) gRegistry.destroy(e);

    UnloadMusicStream(gBGM);
    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();
    return 0;
}