#include "includes/Scene.h"

// Global Constants
constexpr int SCREEN_WIDTH  = 1600,
              SCREEN_HEIGHT = 900,
              FPS           = 120;

constexpr Vector3 ORIGIN = { 0.0f, 0.0f, 0.0f };

constexpr float FIXED_TIMESTEP = 1.0f / (float)FPS;

// Global Variables
Registry    gReg;
GameContext gCtx;

// Function Declarations
void switchToScene(SceneID id);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(SceneID id)
{
    if (gCtx.currentScene != NO_SCENE) unloadScene(gReg, gCtx);
    loadScene(gReg, gCtx, id, ORIGIN);
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Hello 3D World!");
    InitAudioDevice();

    switchToScene(SCENE_1);

    // Camera
    gCtx.camera.position = (Vector3){ 0.0f, 1.65f, 0.0f };  // Camera position
    gCtx.camera.target = (Vector3){ 0.0f, 1.65f, 2.0f };    // Camera looking at point
    gCtx.camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };         // Camera up vector (rotation towards target)
    gCtx.camera.fovy = 70.0f;                               // Camera field-of-view Y
    gCtx.camera.projection = CAMERA_PERSPECTIVE;            // Camera projection type

    DisableCursor();

    SetTargetFPS(FPS);
}

void processInput()
{
    inputSystem(gReg, gCtx);
}

void update()
{
    float ticks     = (float) GetTime();
    float deltaTime = ticks - gCtx.previousTicks;
    gCtx.previousTicks = ticks;

    deltaTime += gCtx.accumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gCtx.accumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        UpdateMusicStream(gCtx.bgm);
        cameraSystem(gReg, gCtx);
        movementSystem(gReg, FIXED_TIMESTEP);
        collisionSystem(gReg);
        followCameraSystem(gReg, gCtx);

        deltaTime -= FIXED_TIMESTEP;
    }
}

void render()
{
    BeginDrawing();

    ClearBackground(ColorFromHex(gCtx.bgColour));

    BeginMode3D(gCtx.camera);

        renderSystem(gReg, ORIGIN);

    EndMode3D();

    DrawText("WASD: Move | Space: Jump | Q: Quit", 20, 20, 20, BLACK);

    EndDrawing();
}

void shutdown()
{
    if (gCtx.currentScene != NO_SCENE) unloadScene(gReg, gCtx);

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gCtx.status == RUNNING)
    {
        processInput();
        update();

        if (gCtx.nextScene != NO_SCENE) switchToScene(gCtx.nextScene);

        render();
    }

    shutdown();

    return 0;
}
