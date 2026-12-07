/**

* Author: Daud Iqbal

* Assignment: Outlive

* Date due: 12/14/2026, 2:00pm

* I pledge that I have completed this assignment without

* collaborating with anyone else, in conformance with the

* NYU School of Engineering Policies and Procedures on

* Academic Misconduct.

**/

#include "CS3113/LevelA.h"
#include "CS3113/LevelB.h"
#include "CS3113/LevelC.h"
#include "CS3113/TextScene.h"
#include "CS3113/ShaderProgram.h"
#include "CS3113/Effects.h"

// Global Constants
constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 576,
              FPS           = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

constexpr char GAME_TITLE[] = "Outlive";

constexpr Color TITLE_COLOUR = {  90, 210, 230, 255 },
                LOSE_COLOUR = { 220,  60,  70, 255 },
                WIN_COLOUR = { 250, 200,  60, 255 };

constexpr float SHAKE_TIME = 0.3f,
                SHAKE_STRENGTH = 6.0f,
                SHAKE_SPEED = 60.0f;

constexpr float HUD_SCALE = 3.0f,
                HUD_MARGIN = 20.0f,
                HEALTH_FILL_OFFSET = 8.0f,
                WAVE_PIP_SIZE = 18.0f,
                WAVE_PIP_SPACING = 8.0f;

constexpr float STATS_LEFT = SCREEN_WIDTH - 230.0f,
                STATS_ICON = 32.0f;
constexpr int   ICON_TIME = 4,
                ICON_DIFFICULTY = 18;

constexpr float PARRY_SHAKE_TIME = 0.15f;

constexpr int   CAVE_STAGE = 2;
constexpr float LOW_HEALTH_RATIO = 0.3f;

constexpr float ABILITY_ICON = 64.0f,
                ABILITY_TOP = SCREEN_HEIGHT - HUD_MARGIN - ABILITY_ICON;
                
constexpr float BOSS_BAR_WIDTH = 400.0f,
                BOSS_BAR_HEIGHT = 16.0f,
                BOSS_BAR_TOP = SCREEN_HEIGHT - 40.0f;

constexpr Color BOSS_BAR_BACK = {  40,  10,  16, 255 },
                BOSS_BAR_FILL = { 200,  48,  48, 255 };

// Global Variables
AppStatus gAppStatus       = RUNNING;
float     gPreviousTicks   = 0.0f,
          gTimeAccumulator = 0.0f;

float gShakeTimer = 0.0f;

Texture2D gHealthBarFrame = {};
Texture2D gHealthBarFill = {};
int gLastPlayerHealth = 0;
int gLastParryCount = 0;
Texture2D gIconTexture = {};

Camera2D gCamera = {};

ShaderProgram gShader;
Effects *gEffects = nullptr;
Vector2 gLightPosition = { 0.0f, 0.0f };

Scene *gCurrentScene = nullptr;
std::map<SceneID, Scene *> gLevels = {};

// carry everything to new level like health, upgrades and abilities
RunState gRun = NEW_RUN;

// Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(Scene *scene)
{
    if (gCurrentScene) gCurrentScene->shutdown();
    gCurrentScene = scene;
    gCurrentScene->initialise();
    if (gCurrentScene->getState().player != nullptr)
        gCamera.target = gCurrentScene->getState().player->getPosition();
    else
        gCamera.target = ORIGIN;

    gShakeTimer = 0.0f;
    gCamera.offset = ORIGIN;
    gLastParryCount = 0;

    gPreviousTicks = static_cast<float>(GetTime());

    if (gCurrentScene->getState().player != nullptr) gEffects->start(POWER_ON);
    else gEffects->start(NO_EFFECT);
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, GAME_TITLE);
    InitAudioDevice();

    gHealthBarFrame = LoadTexture("assets/game/ui/health_bars/green_empty.png");
    gHealthBarFill = LoadTexture("assets/game/ui/health_bars/green_fill.png");
    gIconTexture = LoadTexture("assets/game/ui/icons/icons_set01.png");

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#513A3D", &gRun);
    gLevels[LEVEL_B] = new LevelB(ORIGIN, "#24332A", &gRun);
    gLevels[LEVEL_C] = new LevelC(ORIGIN, "#22223A", &gRun);

    gLevels[MENU] = new TextScene(ORIGIN, "#0B0910", GAME_TITLE,
                                  "Parry everything. Find the beacon. Get off this planet.",
                                  "WASD - move\n"
                                  "J - light attack\n"
                                  "I - heavy attack (hold to charge)\n"
                                  "K - parry (to avoid and deflect an attack)\n"
                                  "L - special ability (starts as a dash)\n"
                                  "Q - quit",
                                  "Press ENTER to start", TITLE_COLOUR,
                                  "assets/game/music/menu.ogg", true);

    gLevels[LOSE] = new TextScene(ORIGIN, "#0B0910", "SYSTEM FAILURE",
                                  "Your droid was scrapped.", nullptr,
                                  "Press ENTER to go back to the menu", LOSE_COLOUR,
                                  "assets/game/music/game_over.ogg", false);

    gLevels[WIN] = new TextScene(ORIGIN, "#0B0910", "PLANET ESCAPED",
                                 "You beat all three stages and got off the planet!", nullptr,
                                 "Press ENTER to go back to the menu", WIN_COLOUR,
                                 "assets/game/music/victory_sting.ogg", false);

    gEffects = new Effects(ORIGIN, SCREEN_WIDTH, SCREEN_HEIGHT);

    switchToScene(gLevels[MENU]);

    gCamera.offset = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom = 1.0f;

    SetTargetFPS(FPS);
}

void processInput()
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
    
    // debug purposes
    if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_THREE)) {
        gRun = NEW_RUN;

        if (IsKeyPressed(KEY_ONE)) switchToScene(gLevels[LEVEL_A]);
        else if (IsKeyPressed(KEY_TWO)) switchToScene(gLevels[LEVEL_B]);
        else switchToScene(gLevels[LEVEL_C]);
    }
    
    // za menu
    if (gCurrentScene->getState().player == nullptr) {
        if (IsKeyPressed(KEY_ENTER)) {
            gRun = NEW_RUN;
            if (gCurrentScene == gLevels[MENU]) { switchToScene(gLevels[LEVEL_A]); }
            else switchToScene(gLevels[MENU]); }

        return; }
    
    gCurrentScene->getState().player->resetMovement();

    if (IsKeyDown(KEY_A)) gCurrentScene->getState().player->moveLeft();
    else if (IsKeyDown(KEY_D)) gCurrentScene->getState().player->moveRight();

    if (IsKeyDown(KEY_W)) gCurrentScene->getState().player->moveUp();
    else if (IsKeyDown(KEY_S)) gCurrentScene->getState().player->moveDown();

    if (GetLength(gCurrentScene->getState().player->getMovement()) > 1.0f) {
        gCurrentScene->getState().player->normaliseMovement(); 
    }
}

void update()
{
    // Delta time
    float ticks = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;

    deltaTime += gTimeAccumulator;
    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        gEffects->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;
        
        if (gCurrentScene->getState().player == nullptr) continue;

        // camera follows player
        Vector2 currentPlayerPosition = gCurrentScene->getState().player->getPosition();

        // camera stops at map edge
        Map *map = gCurrentScene->getState().map;
        float minCameraX = map->getLeftBoundary() + ORIGIN.x;
        float maxCameraX = map->getRightBoundary() - ORIGIN.x;
        float minCameraY = map->getTopBoundary() + ORIGIN.y;
        float maxCameraY = map->getBottomBoundary() - ORIGIN.y;

        if (currentPlayerPosition.x < minCameraX) currentPlayerPosition.x = minCameraX;
        if (currentPlayerPosition.x > maxCameraX) currentPlayerPosition.x = maxCameraX;
        if (currentPlayerPosition.y < minCameraY) currentPlayerPosition.y = minCameraY;
        if (currentPlayerPosition.y > maxCameraY) currentPlayerPosition.y = maxCameraY;

        panCamera(&gCamera, &currentPlayerPosition);
        gLightPosition = gCurrentScene->getState().player->getPosition();
        if (gShakeTimer > 0.0f)
        {
            gShakeTimer -= FIXED_TIMESTEP;

            gCamera.offset = {
                ORIGIN.x + SHAKE_STRENGTH * cos(gShakeTimer * SHAKE_SPEED),
                ORIGIN.y + SHAKE_STRENGTH * cos(gShakeTimer * SHAKE_SPEED * 1.5f)
            };
        }
        else gCamera.offset = ORIGIN;
    }

    gTimeAccumulator = deltaTime;
}

void render()
{
    BeginDrawing();
    float healthRatio = 1.0f;
    if (gCurrentScene->getState().player != nullptr)
        healthRatio = static_cast<float>(gCurrentScene->getState().playerHealth) /
                      gCurrentScene->getState().playerMaxHealth;

    BeginMode2D(gCamera);
    gShader.begin();

    gCurrentScene->render();
    gShader.setVector2("lightPosition", gLightPosition);
    gShader.setInt("isDark", gCurrentScene->getState().stage == CAVE_STAGE);
    gShader.setInt("isLowHealth", healthRatio < LOW_HEALTH_RATIO);
    gShader.setFloat("healthRatio", healthRatio);

    gShader.end();
    EndMode2D();

    if (gCurrentScene->getState().player != nullptr)
    {
        float frameWidth = static_cast<float>(gHealthBarFrame.width);
        float frameHeight = static_cast<float>(gHealthBarFrame.height);

        DrawTexturePro(
            gHealthBarFrame,
            { 0.0f, 0.0f, frameWidth, frameHeight },
            { HUD_MARGIN, HUD_MARGIN, frameWidth * HUD_SCALE, frameHeight * HUD_SCALE },
            { 0.0f, 0.0f }, 0.0f, WHITE
        );

        int health     = gCurrentScene->getState().playerHealth;
        int maxHealth  = gCurrentScene->getState().playerMaxHealth;
        float healthLeft = health / static_cast<float>(maxHealth);
        float fillWidth  = gHealthBarFill.width * healthLeft;
        float fillHeight = static_cast<float>(gHealthBarFill.height);

        DrawTexturePro(
            gHealthBarFill,
            { 0.0f, 0.0f, fillWidth, fillHeight },
            { HUD_MARGIN + HEALTH_FILL_OFFSET * HUD_SCALE, HUD_MARGIN,
              fillWidth * HUD_SCALE, fillHeight * HUD_SCALE },
            { 0.0f, 0.0f }, 0.0f, WHITE
        );

        DrawText(TextFormat("%d / %d", health, maxHealth),
                 static_cast<int>(HUD_MARGIN + frameWidth * HUD_SCALE + 12.0f),
                 static_cast<int>(HUD_MARGIN + 4.0f), 22, WHITE);

        for (int i = 0; i < WAVE_COUNT; i++)
        {
            Color pipColour = LIGHTGRAY;
            if (i < gCurrentScene->getState().wavesCleared) pipColour = SKYBLUE;
            DrawRectangle(
                static_cast<int>(HUD_MARGIN + i * (WAVE_PIP_SIZE + WAVE_PIP_SPACING)),
                static_cast<int>(HUD_MARGIN + frameHeight * HUD_SCALE + WAVE_PIP_SPACING),
                static_cast<int>(WAVE_PIP_SIZE),
                static_cast<int>(WAVE_PIP_SIZE),
                pipColour
            );
        }

        DrawText(TextFormat("STAGE %d", gCurrentScene->getState().stage + 1),
                 static_cast<int>(HUD_MARGIN + WAVE_COUNT * (WAVE_PIP_SIZE + WAVE_PIP_SPACING) + 8.0f),
                 static_cast<int>(HUD_MARGIN + frameHeight * HUD_SCALE + WAVE_PIP_SPACING), 18, LIGHTGRAY);

        GameState state = gCurrentScene->getState();
        int minutes = static_cast<int>(state.survivalTime) / 60;
        int seconds = static_cast<int>(state.survivalTime) % 60;
        int icons[2] = { ICON_TIME, ICON_DIFFICULTY };
        const char *values[2] = {
            TextFormat("%02d:%02d", minutes, seconds),
            TextFormat("%d", state.difficulty)
        };

        for (int i = 0; i < 2; i++)
        {
            float x = STATS_LEFT + i * 115.0f;
            DrawTexturePro(
                gIconTexture,
                getUVRectangle(&gIconTexture, icons[i], 5, 8),
                { x, HUD_MARGIN, STATS_ICON, STATS_ICON },
                { 0.0f, 0.0f }, 0.0f, WHITE
            );
            DrawText(values[i], static_cast<int>(x + STATS_ICON + 6.0f), static_cast<int>(HUD_MARGIN + 6.0f), 22, WHITE);
        }

        float ready = state.abilityReady;

        DrawRectangle(static_cast<int>(HUD_MARGIN), static_cast<int>(ABILITY_TOP),
                      static_cast<int>(ABILITY_ICON), static_cast<int>(ABILITY_ICON), Fade(BLACK, 0.5f));

        Color iconTint = WHITE;
        if (ready < 1.0f) iconTint = GRAY;

        DrawTexturePro(
            gIconTexture,
            getUVRectangle(&gIconTexture, state.abilityIcon, 5, 8),
            { HUD_MARGIN, ABILITY_TOP, ABILITY_ICON, ABILITY_ICON },
            { 0.0f, 0.0f }, 0.0f, iconTint
        );

        if (ready < 1.0f)
        {
            DrawRectangle(static_cast<int>(HUD_MARGIN), static_cast<int>(ABILITY_TOP),
                          static_cast<int>(ABILITY_ICON),
                          static_cast<int>(ABILITY_ICON * (1.0f - ready)), Fade(BLACK, 0.6f));
        }
        DrawRectangleLines(static_cast<int>(HUD_MARGIN), static_cast<int>(ABILITY_TOP),
                           static_cast<int>(ABILITY_ICON), static_cast<int>(ABILITY_ICON), LIGHTGRAY);

        DrawText("L", static_cast<int>(HUD_MARGIN + ABILITY_ICON + 10.0f),
                 static_cast<int>(ABILITY_TOP + 8.0f), 22, LIGHTGRAY);
        DrawText(state.abilityName, static_cast<int>(HUD_MARGIN + ABILITY_ICON + 10.0f),
                 static_cast<int>(ABILITY_TOP + 36.0f), 20, WHITE);

        int bossHealth = gCurrentScene->getState().bossHealth;

        if (bossHealth > 0)
        {
            float barLeft = ORIGIN.x - BOSS_BAR_WIDTH / 2.0f;
            float filled = BOSS_BAR_WIDTH * bossHealth / state.bossMaxHealth;

            DrawRectangle(static_cast<int>(barLeft), static_cast<int>(BOSS_BAR_TOP),
                          static_cast<int>(BOSS_BAR_WIDTH), static_cast<int>(BOSS_BAR_HEIGHT), BOSS_BAR_BACK);
            DrawRectangle(static_cast<int>(barLeft), static_cast<int>(BOSS_BAR_TOP),
                          static_cast<int>(filled), static_cast<int>(BOSS_BAR_HEIGHT), BOSS_BAR_FILL);
            DrawRectangleLines(static_cast<int>(barLeft), static_cast<int>(BOSS_BAR_TOP),
                               static_cast<int>(BOSS_BAR_WIDTH), static_cast<int>(BOSS_BAR_HEIGHT), BLACK);

            const char *bossName = state.bossName;
            DrawText(bossName, static_cast<int>(ORIGIN.x) - MeasureText(bossName, 20) / 2,
                     static_cast<int>(BOSS_BAR_TOP - 26.0f), 20, WHITE);
        }
    }
    gCurrentScene->renderUI();
    gEffects->render();
    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;

    gLevels.clear();

    UnloadTexture(gHealthBarFrame);
    UnloadTexture(gHealthBarFill);
    UnloadTexture(gIconTexture);

    gShader.unload();

    delete gEffects;
    gEffects = nullptr;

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

        if (gCurrentScene->getState().player != nullptr)
        {
            int playerHealth = gCurrentScene->getState().playerHealth;

            if (playerHealth < gLastPlayerHealth) gShakeTimer = SHAKE_TIME;

            // droid loses all the health and shuts down
            if (playerHealth <= 0 && gLastPlayerHealth > 0) gEffects->start(POWER_OFF);

            gLastPlayerHealth = playerHealth;
            int parryCount = gCurrentScene->getState().parryCount;
            if (parryCount > gLastParryCount) gShakeTimer = PARRY_SHAKE_TIME;
            gLastParryCount = parryCount;
        }

        if (gCurrentScene->getState().nextSceneID != NO_SCENE) {
            SceneID id = gCurrentScene->getState().nextSceneID;
            switchToScene(gLevels[id]);
        }
        render();
    }

    shutdown();

    return 0;
}
