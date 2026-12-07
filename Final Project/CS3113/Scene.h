#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"

struct GameState
{
    Entity *player;
    Map *map;

    int playerHealth;
    int playerMaxHealth;
    float survivalTime;
    int difficulty;
    int parryCount;
    int wavesCleared;
    int bossHealth;
    int bossMaxHealth;
    const char *bossName;
    int stage;
    const char *abilityName;
    int abilityIcon;
    float abilityReady;
    Music bgm;
    SceneID nextSceneID;
};

class Scene
{
protected:
    GameState   mGameState;
    Vector2     mOrigin;
    const char *mBGColourHexCode = "#000000";

public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode);
    virtual ~Scene() {}

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;
    virtual void renderUI() {}

    GameState   getState()           const { return mGameState;        }
    Vector2     getOrigin()          const { return mOrigin;           }
    const char *getBGColourHexCode() const { return mBGColourHexCode; }
};

#endif // SCENE_H
