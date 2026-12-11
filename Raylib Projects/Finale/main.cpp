#include "includes/Systems.h"

// Global Constants
constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// Global Variables
Registry    gRegistry;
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
    if (gCtx.currentScene != NO_SCENE) unloadScene(gRegistry, gCtx);
    loadScene(gRegistry, gCtx, id, ORIGIN);
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Effects & Shaders");
    InitAudioDevice();

    gCtx.shader       = LoadShader("shaders/vertex.glsl", "shaders/fragment.glsl");
    gCtx.shaderLoaded = gCtx.shader.id != 0;
    if (!gCtx.shaderLoaded) printf("Failed to load shader\n");

    switchToScene(LEVEL_A);

    gCtx.camera.offset   = ORIGIN;
    gCtx.camera.rotation = 0.0f;
    gCtx.camera.zoom     = 1.0f;

    gCtx.transition = makeScreenEffect(gRegistry, ORIGIN,
                                       (float) SCREEN_WIDTH  * 1.5f,
                                       (float) SCREEN_HEIGHT * 1.5f);
    startEffect(gRegistry, gCtx.transition, SHRINK);
    gRegistry.effectStates.at(gCtx.transition).speed = 2.0f;

    SetTargetFPS(FPS);
}

void processInput()
{
    inputSystem(gRegistry, gCtx);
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

        aiSystem(gRegistry);
        physicsSystem(gRegistry, FIXED_TIMESTEP);
        animationSystem(gRegistry, FIXED_TIMESTEP);
        sceneSystem(gRegistry, gCtx);

        cameraSystem(gRegistry, gCtx, ORIGIN.y);
        gRegistry.anchors.at(gCtx.transition).viewOffset = gCtx.cameraTarget;
        effectUpdateSystem(gRegistry, FIXED_TIMESTEP);

        deltaTime -= FIXED_TIMESTEP;
    }
}

void render()
{
    BeginDrawing();
    BeginMode2D(gCtx.camera);

    if (gCtx.shaderLoaded)
    {
        BeginShaderMode(gCtx.shader);

        int loc = GetShaderLocation(gCtx.shader, "lightPosition");
        if (loc != -1)
            SetShaderValue(gCtx.shader, loc, &gCtx.lightPosition, SHADER_UNIFORM_VEC2);
    }

    ClearBackground(ColorFromHex(gCtx.bgColour));
    renderSystem(gRegistry);
    tilemapRenderSystem(gRegistry);

    if (gCtx.shaderLoaded) EndShaderMode();

    effectRenderSystem(gRegistry);

    EndMode2D();
    EndDrawing();
}

void shutdown()
{
    if (gCtx.currentScene != NO_SCENE) unloadScene(gRegistry, gCtx);
    if (gCtx.shaderLoaded) UnloadShader(gCtx.shader);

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