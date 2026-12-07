#ifndef LEVEL_H
#define LEVEL_H

#include "Scene.h"

// the arena is 26 tiles wide and 16 tiles tall
constexpr int LEVEL_WIDTH  = 26,
              LEVEL_HEIGHT = 16;

constexpr float SPRITE_SCALE = 3.0f;

constexpr int PLAYER_SPEED     = 270,
              IDLE_FRAME_SPEED = 9,
              RUN_FRAME_SPEED  = 17;

constexpr float LEVEL_MUSIC_VOLUME = 0.5f;

constexpr int ATTACK_FRAME_SPEED = 17,
              HEAVY_FRAME_SPEED  = 14,
              LIGHT_1_HIT_FRAME  = 4,
              LIGHT_1_LAST_FRAME = 8,
              LIGHT_2_HIT_FRAME  = 5,
              LIGHT_2_LAST_FRAME = 10,
              HEAVY_HIT_FRAME    = 5,
              HEAVY_LAST_FRAME   = 10;

constexpr float SWORD_REACH  = 150.0f,
                SWORD_HEIGHT = 110.0f;

constexpr int LIGHT_DAMAGE      = 10,
              HEAVY_DAMAGE      = 25,
              PLAYER_MAX_HEALTH = 100;

constexpr float PLAYER_HURT_FLASH = 1.0f,
                KNOCKBACK_TIME    = 0.15f,
                KNOCKBACK_POWER   = 4.0f;

enum EnemyType { ENEMY_CRAWLER, ENEMY_CHARGER, ENEMY_ZAPPER, ENEMY_ROCK,
                 ENEMY_TOOTH, ENEMY_SHIELDER, ENEMY_ASSASSIN, ENEMY_STORM, ENEMY_TYPE_COUNT };

struct EnemyInfo
{
    const char *texture;
    Vector2     cell;
    Vector2     sheet;
    Vector2     body;
    AIType      ai;
    int         health;
    int         speed;
    int         damage;
    int         slots;
    float       deathTime;
    bool        armored;
    float       spawnTime;
};

const EnemyInfo ENEMY_INFO[ENEMY_TYPE_COUNT] = {
    // crawler
    { "assets/game/characters/small_monster.png",  { 142.0f, 40.0f }, { 10, 13 }, { 21.0f, 36.0f },
      CRAWLER, 30, 120, 8,  8, 0.65f, false, 0.0f },
    
      // charger
    { "assets/game/characters/ball_chain_bot.png", { 130.0f, 40.0f }, { 14, 8 },  { 18.0f, 24.0f },
      CHARGER, 40, 130, 12, 3, 0.5f, false, 0.0f },
    
      // zapper
    { "assets/game/characters/droid_zapper.png",   { 84.0f, 48.0f },  { 10, 10 }, { 19.0f, 35.0f },
      ZAPPER,  20, 100, 8,  3, 0.6f, false, 0.6f },

    // rock beast
    { "assets/game/characters/trash_monster.png",  { 62.0f, 58.0f },  { 8, 11 },  { 57.0f, 45.0f },
      CRAWLER, 75, 80,  15, 2, 1.1f, true,  1.0f },

    // tooth walker (jungle)
    { "assets/game/characters/tooth_walker.png",   { 62.0f, 58.0f },  { 10, 9 },  { 14.0f, 40.0f },
      CHARGER, 35, 140, 12, 3, 0.9f, false, 0.0f },

    // shielder (jungle)
    { "assets/game/characters/shielder.png",       { 88.0f, 32.0f },  { 16, 14 }, { 20.0f, 23.0f },
      CRAWLER, 60, 90,  15, 2, 0.5f, true,  1.0f },

    // assassin (caves)
    { "assets/game/characters/assassin.png",       { 178.0f, 166.0f },{ 14, 45 }, { 20.0f, 48.0f },
      CHARGER, 35, 150, 14, 3, 0.6f, false, 0.5f },

    // storm head (caves)
    { "assets/game/characters/storm_head.png",     { 132.0f, 206.0f },{ 10, 21 }, { 20.0f, 40.0f },
      CRAWLER, 30, 110, 12, 3, 0.8f, false, 0.0f }
};

constexpr int ENEMY_COUNT       = 27,
              ENEMY_FRAME_SPEED = 10;

constexpr float CRAWLER_HURT_FLASH  = 0.15f,
                CRAWLER_WHIP_HEIGHT = 70.0f,
                ZAPPER_MUZZLE_X     = 30.0f,
                ZAPPER_MUZZLE_Y     = -20.0f,
                CLANG_TIME          = 11.0f / 17.0f;

//parry
constexpr float PARRY_WINDOW = 0.5f,
                PARRY_LOCK_TIME = 0.5f,
                PARRY_COOLDOWN = 1.0f,
                STUN_TIME = 1.2f;

constexpr int STUN_DAMAGE_MULTIPLIER = 3;

constexpr int EFFECT_FRAME_SPEED = 17,
              LOOP_FRAME_SPEED   = 13;

constexpr float SHIELD_BREAK_TIME  = 8.0f / EFFECT_FRAME_SPEED,
                PARRY_SPARK_TIME   = 13.0f / EFFECT_FRAME_SPEED,
                SHIELD_OFFSET_Y    = -30.0f,
                STARS_OFFSET_Y     = -70.0f,
                COOLDOWN_BAR_WIDTH = 60.0f; 

constexpr int   DEATH_FRAME_SPEED    = 10;
constexpr float DEATH_ANIMATION_TIME = 7.0f / DEATH_FRAME_SPEED,
                LOSE_SCREEN_DELAY    = 2.0f;

constexpr int STAGE_HEAL = 50;

constexpr float BANNER_TIME = 3.0f;

struct Decoration
{
    const char *texture;
    Vector2 size; // the png's size in pixels
    Vector2 tile;
};

constexpr int MAX_DECORATIONS = 10;
struct Ambient
{
    const char *texture;
    Vector2 cell;
    Vector2 sheet;
    int frames;
    float scale;
    int frameSpeed;
};

constexpr int AMBIENT_SPOTS = 5;

constexpr int WAVE_COUNT = 3;
constexpr int CRAWLER_SPEED_PER_WAVE = 10,
              MAX_ALIVE              = 4,
              WAVE_HEAL              = 30;

constexpr float FIRST_WAVE_DELAY    = 1.5f,
                WAVE_BREAK_TIME     = 3.0f,
                SPAWN_INTERVAL      = 0.8f,
                SPAWN_FLASH_TIME    = 0.6f,
                SAFE_SPAWN_DISTANCE = 300.0f,
                BEAM_TIME           = 13.0f / EFFECT_FRAME_SPEED,
                BEAM_OFFSET_Y       = -36.0f;

constexpr int SPAWN_POINT_COUNT = 8;
constexpr Vector2 SPAWN_POINTS[SPAWN_POINT_COUNT] = {
    {  2.5f,  2.5f }, { 13.5f,  2.5f }, { 23.5f,  2.5f },
    { 24.5f,  7.5f },
    { 23.5f, 13.5f }, { 13.5f, 13.5f }, {  2.5f, 13.5f }, 
    {  1.5f,  7.5f } 
};

constexpr float BOSS_SCALE = 4.0f;
constexpr int   BOSS_SHOTS        = 3,
                BOSS_ANGRY_SHOTS  = 5;

constexpr float BOSS_ARRIVE_DELAY   = 2.0f,
                BOSS_STUN_TIME      = 1.6f,
                BOSS_STARS_OFFSET_Y = -130.0f;

struct BossInfo
{
    const char *name;
    const char *texture;
    Vector2 cell;
    Vector2 sheet;
    Vector2 body;
    float scale;
    int health;
    int speed;
    int frameSpeed;
    float deathTime;
    Vector2 muzzle;
};

struct StageData
{
    int number;
    const char *name;
    const char *music;
    const char *pod;

    int        decorationCount;
    Decoration decorations[MAX_DECORATIONS];

    Ambient ambient;
    int ambientCount;
    Vector2 ambientTiles[AMBIENT_SPOTS];

    // how many of each enemy every wave sends
    int waveMix[WAVE_COUNT][ENEMY_TYPE_COUNT];

    BossInfo boss;
    std::map<Direction, std::vector<int>> bossIdle, bossWalk, bossPrep, bossShoot, bossDeath;
};
constexpr int   BOLT_COUNT     = 8,
                BOLT_SPEED     = 420,
                BOLT_DAMAGE    = 12,
                REFLECT_DAMAGE = 40;

constexpr float BOLT_SCALE      = 2.0f,
                BOLT_SIZE       = 28.0f,
                BOLT_INTERVAL   = 0.25f,
                BOLT_BURST_TIME = 5.0f / EFFECT_FRAME_SPEED;

constexpr float POD_X             = 13.0f,
                POD_Y             = 4.6f,
                POD_EXIT_DISTANCE = 150.0f,
                AURA_OFFSET_Y     = 25.0f,
                PULSE_TIME        = 14.0f / EFFECT_FRAME_SPEED,
                EXPLOSION_TIME    = 19.0f / 14.0f; 

constexpr int   SLAM_DAMAGE    = 18;
constexpr float SLAM_OFFSET_Y  = 80.0f,
                SLAM_WAVE_TIME = 16.0f / 14.0f;

enum StagePhase { PHASE_WAVES, PHASE_BOSS_CALLED, PHASE_BOSS, PHASE_EXIT };

// abilty dash
constexpr int   DASH_SPEED    = 900;
constexpr float DASH_TIME     = 0.16f,
                DASH_COOLDOWN = 0.9f,
                DUST_TIME     = 13.0f / EFFECT_FRAME_SPEED,
                DUST_OFFSET_Y = 40.0f;

enum AbilityType { ABILITY_DASH, ABILITY_STORM, ABILITY_NOVA, ABILITY_COUNT };

struct Ability
{
    const char *name;
    float cooldown;
    int icon;
};

const Ability ABILITIES[ABILITY_COUNT] = {
    { "DASH",       DASH_COOLDOWN, 1  },
    { "STORM CALL", 6.0f,          22 },
    { "NOVA",       5.0f,          27 }
};

// ability card storm call, cals in lightning 
constexpr int   STORM_TARGETS  = 3, // target it can hit
                STORM_DAMAGE   = 30;
constexpr float STORM_RANGE    = 600.0f,
                STORM_STUN     = 1.0f,
                STORM_TIME     = 16.0f / 20.0f,
                STORM_OFFSET_Y = -110.0f;

// upgrade ablity card nova blast
constexpr int   NOVA_DAMAGE   = 25;
constexpr float NOVA_RADIUS   = 220.0f,
                NOVA_SCALE    = 7.0f,
                NOVA_OFFSET_Y = -50.0f,
                NOVA_TIME     = 13.0f / EFFECT_FRAME_SPEED;

// upgrade cards
constexpr int   CARD_COUNT     = 3,
                REPAIR_AMOUNT  = 40,
                PLATING_AMOUNT = 25,
                SERVOS_BONUS   = 40;

constexpr float BLADE_BONUS      = 0.3f,
                SHIELD_BONUS     = 0.1f,
                THRUSTERS_FACTOR = 0.65f,
                CARD_INPUT_DELAY = 0.5f,
                CARD_SCALE       = 1.5f,
                CARD_SPACING     = 40.0f,
                CARD_TOP         = 125.0f,
                CARD_LIFT        = 16.0f,
                ICON_SIZE        = 96.0f;

constexpr int ICON_ROWS = 5,
              ICON_COLS = 8;

// light combo
constexpr int LIGHT_3_DAMAGE = 15;

// charged heavy
constexpr float CHARGE_TIME         = 0.6f,
                CHARGE_MULTIPLIER   = 2.0f; // double damage for full charge

// risk of rain type difficulty, the longer you take the more the multiplier
constexpr float DIFFICULTY_STEP     = 60.0f;
constexpr int HEALTH_PER_DIFFICULTY = 5,
              SPEED_PER_DIFFICULTY  = 5;

constexpr int SIPHON_AMOUNT         = 2; // a hit heals this much
constexpr float QUICK_CHARGE_FACTOR = 0.6f; // Quick Charge: charge time x 0.6

enum UpgradeType { UPGRADE_REPAIR, UPGRADE_PLATING, UPGRADE_BLADE, UPGRADE_SERVOS,
                   UPGRADE_SHIELD, UPGRADE_THRUSTERS, UPGRADE_SIPHON, UPGRADE_QUICK_CHARGE,
                   UPGRADE_DASH, UPGRADE_STORM, UPGRADE_NOVA,
                   UPGRADE_COUNT };

struct Upgrade
{
    const char *name;
    const char *line1;
    const char *line2;
    int icon;
};

const Upgrade UPGRADES[UPGRADE_COUNT] = {
    { "REPAIR KIT",    "Repair 40 health", "right now",       10 }, // plus
    { "ARMOR PLATING", "+25 max health",   "and 25 health",   15 }, // heart
    { "POWER BLADE",   "+30% sword",       "damage",          14 }, // blade
    { "LEG SERVOS",    "+15% move",        "speed",           28 }, // running figure
    { "WIDE SHIELD",   "Parry window",     "+0.1 seconds",    17 }, // shield
    { "THRUSTERS",     "Ability cools",    "down 35% faster", 16 }, // circle arrows
    { "SIPHON CORE",   "Every sword hit",  "heals 2",          3 }, // drop
    { "QUICK CHARGE",  "Charged heavy",    "charges faster",   2 }, // energy
    { "DASH",          "L: quick dash",    "dodges hits",      1 }, // ability dash
    { "STORM CALL",    "L: lightning hits", "3 closest foes",  22 }, // lightning thunder type 
    { "NOVA",          "L: blast around",  "you, stops shots", 27 } // ability a huge blast
};

enum PlayerAction { PLAYER_FREE, PLAYER_LIGHT_1, PLAYER_LIGHT_2, PLAYER_HEAVY, PLAYER_PARRY, PLAYER_DEAD,
                    PLAYER_DASH, PLAYER_LIGHT_3, PLAYER_CHARGING };

struct RunState
{
    int health;
    int maxHealth;
    float survivalTime;
    float damageMultiplier;
    int playerSpeed;
    float parryWindow;
    float cooldownFactor;
    int siphonAmount;
    float chargeTime;
    int ability;
};

const RunState NEW_RUN = { PLAYER_MAX_HEALTH, PLAYER_MAX_HEALTH, 0.0f, 1.0f, PLAYER_SPEED,
                           PARRY_WINDOW, 1.0f, 0, CHARGE_TIME, ABILITY_DASH };

class Level : public Scene
{
private:
    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {
         1,  2,  4,  5,  1,  2,  4,  5,  1,  2,  4,  5,  1,  2,  4,  5,  1,  2,  4,  5,  1,  2,  4,  5,  1,  2,
         6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,
         5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
         4,  0,  0,  0, 12, 11,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  8,  7,  0,  0,  0,  5,
         3,  0,  0,  0,  7,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  8,  0,  0,  0,  4,
         2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  3,
         1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  9,  0,  0,  0,  0, 10,  0,  0,  0,  0,  0,  0,  0,  0,  0,  2,
         6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,
         5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
         4,  0,  0,  0,  0,  0,  0,  0,  0,  0, 12,  0,  0,  0,  0,  7,  0,  0,  0,  0,  0,  0,  0,  0,  0,  5,
         3,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4,
         2,  0,  0,  0,  8,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  9,  0,  0,  0,  3,
         1,  0,  0,  0,  9,  8,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 11, 10,  0,  0,  0,  2,
         6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,
         5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  6,
         4,  5,  1,  2,  4,  5,  1,  2,  4,  5,  1,  2,  4,  5,  1,  2,  4,  5,  1,  2,  4,  5,  1,  2,  4,  5
    };

    std::map<Direction, std::vector<int>> mIdleAnimation = {
        { RIGHT, {  0,  1,  2,  3,  4,  5 } },
        { LEFT,  { 20, 21, 22, 23, 24, 25 } },
    };

    std::map<Direction, std::vector<int>> mRunAnimation = {
        { RIGHT, { 40, 41, 42, 43, 44, 45 } },
        { LEFT,  { 60, 61, 62, 63, 64, 65 } },
    };

    bool mPlayerIsRunning = false;

    // swing 1 the forward slash
    std::map<Direction, std::vector<int>> mLight1Animation = {
        { RIGHT, { 120, 121, 122, 123, 124, 125, 126, 127, 128 } },
        { LEFT,  { 140, 141, 142, 143, 144, 145, 146, 147, 148 } },
    };

    // swing 2 the overhead
    std::map<Direction, std::vector<int>> mLight2Animation = {
        { RIGHT, { 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139 } },
        { LEFT,  { 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159 } },
    };

    // heave plays same overhead slash but slower
    std::map<Direction, std::vector<int>> mHeavyAnimation = {
        { RIGHT, { 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139 } },
        { LEFT,  { 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159 } },
    };

    PlayerAction mPlayerAction = PLAYER_FREE;
    Direction mAttackDirection  = RIGHT;
    bool mComboQueued = false;
    bool mOnLastFrame = false;

    bool mLightKeyWasDown = false;
    bool mHeavyKeyWasDown = false;

    Entity *mSwordHitbox = nullptr;

    Sound mLightSwingSound = {};
    Sound mHeavySwingSound = {};

    void startAttack(PlayerAction action);
    void updateAttack();

    std::map<Direction, std::vector<int>> mEnemyWalk[ENEMY_TYPE_COUNT] = {
        { { RIGHT, { 26, 27, 28, 29, 30, 31 } }, { LEFT, { 39, 40, 41, 42, 43, 44 } } },
        { { RIGHT, { 16, 17, 18, 19, 20, 21, 22, 23 } }, { LEFT, { 24, 25, 26, 27, 28, 29, 30, 31 } } },
        { { RIGHT, { 20, 21, 22, 23, 24, 25 } }, { LEFT, { 30, 31, 32, 33, 34, 35 } } },
        { { RIGHT, { 0, 1, 2, 3, 4, 5 } }, { LEFT, { 11, 12, 13, 14, 15, 16 } } },
        { { RIGHT, { 0, 1, 2, 3, 4, 5 } }, { LEFT, { 9, 10, 11, 12, 13, 14 } } },
        { { RIGHT, { 28, 29, 30, 31, 32, 33 } }, { LEFT, { 42, 43, 44, 45, 46, 47 } } },
        { { RIGHT, { 180, 181, 182, 183, 184, 185, 186, 187 } }, { LEFT, { 225, 226, 227, 228, 229, 230, 231, 232 } } },
        { { RIGHT, { 42, 43, 44, 45, 46, 47, 48, 49, 50, 51 } }, { LEFT, { 63, 64, 65, 66, 67, 68, 69, 70, 71, 72 } } }
    };

    // a warning so player can time the parry
    std::map<Direction, std::vector<int>> mEnemyWindup[ENEMY_TYPE_COUNT] = {
        { { RIGHT, { 52, 53, 54, 55, 56, 57 } }, { LEFT, { 65, 66, 67, 68, 69, 70 } } },
        { { RIGHT, { 32, 33, 48, 49, 50, 51 } }, { LEFT, { 40, 41, 56, 57, 58, 59 } } },
        { { RIGHT, { 40, 41, 42 } }, { LEFT, { 50, 51, 52 } } },
        { { RIGHT, { 66, 66, 67, 67, 68, 68 } }, { LEFT, { 77, 77, 78, 78, 79, 79 } } },
        { { RIGHT, { 72, 73, 74, 75 } }, { LEFT, { 81, 82, 83, 84 } } },
        { { RIGHT, { 140, 141, 142, 143, 144, 145 } }, { LEFT, { 154, 155, 156, 157, 158, 159 } } },
        { { RIGHT, { 270, 271, 272, 273 } }, { LEFT, { 315, 316, 317, 318 } } },
        { { RIGHT, { 86, 87, 88, 89, 90 } }, { LEFT, { 107, 108, 109, 110, 111 } } }
    };

    // the enemy attaking pattern
    std::map<Direction, std::vector<int>> mEnemyAttack[ENEMY_TYPE_COUNT] = {
        { { RIGHT, { 58, 59, 60 } }, { LEFT, { 71, 72, 73 } } },
        { { RIGHT, { 64, 65, 66, 67 } }, { LEFT, { 72, 73, 74, 75 } } },
        { { RIGHT, { 43, 44, 45, 46, 47, 48, 49 } }, { LEFT, { 53, 54, 55, 56, 57, 58, 59 } } },
        { { RIGHT, { 69, 70, 71 } }, { LEFT, { 80, 81, 82 } } },
        { { RIGHT, { 76, 77 } }, { LEFT, { 85, 86 } } },
        { { RIGHT, { 146, 147, 148 } }, { LEFT, { 160, 161, 162 } } },
        { { RIGHT, { 274, 275, 277, 283 } }, { LEFT, { 319, 320, 322, 328 } } },
        { { RIGHT, { 91, 92, 93 } }, { LEFT, { 112, 113, 114 } } }
    };

    std::map<Direction, std::vector<int>> mEnemyRecover[ENEMY_TYPE_COUNT] = {
        { { RIGHT, { 61, 62, 63, 64 } }, { LEFT, { 74, 75, 76, 77 } } },
        { { RIGHT, { 0, 1, 2, 3, 4 } }, { LEFT, { 8, 9, 10, 11, 12 } } },
        { { RIGHT, { 4, 5 } }, { LEFT, { 14, 15 } } },
        { { RIGHT, { 72, 73, 74, 75 } }, { LEFT, { 83, 84, 85, 86 } } },
        { { RIGHT, { 18, 19, 20, 21 } }, { LEFT, { 27, 28, 29, 30 } } },
        { { RIGHT, { 149, 150, 151, 152 } }, { LEFT, { 163, 164, 165, 166 } } },
        { { RIGHT, { 284, 285, 286, 287, 288 } }, { LEFT, { 329, 330, 331, 332, 333 } } },
        { { RIGHT, { 100, 101, 102, 103 } }, { LEFT, { 121, 122, 123, 124 } } }
    };

    // enemies arrive they just teleported in to map
    std::map<Direction, std::vector<int>> mEnemySpawn[ENEMY_TYPE_COUNT] = {
        { { RIGHT, { 0, 1, 2, 3, 4, 5 } }, { LEFT, { 13, 14, 15, 16, 17, 18 } } },
        { { RIGHT, { 0, 1, 2, 3, 4 } }, { LEFT, { 8, 9, 10, 11, 12 } } },
        { { RIGHT, { 0, 1, 2, 3, 4, 5 } }, { LEFT, { 10, 11, 12, 13, 14, 15 } } },
        { { RIGHT, { 22, 23, 24, 25, 26, 27 } }, { LEFT, { 33, 34, 35, 36, 37, 38 } } },
        { { RIGHT, { 18, 19, 20, 21 } }, { LEFT, { 27, 28, 29, 30 } } },
        { { RIGHT, { 84, 85, 86, 87, 88, 89 } }, { LEFT, { 98, 99, 100, 101, 102, 103 } } },
        { { RIGHT, { 364, 365, 366, 367, 368 } }, { LEFT, { 409, 410, 411, 412, 413 } } },
        { { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8 } }, { LEFT, { 21, 22, 23, 24, 25, 26, 27, 28, 29 } } }
    };

    // idle and when parried enemy stands still
    std::map<Direction, std::vector<int>> mEnemyIdle[ENEMY_TYPE_COUNT] = {
        { { RIGHT, { 0, 1, 2, 3, 4, 5 } }, { LEFT, { 13, 14, 15, 16, 17, 18 } } },
        { { RIGHT, { 0, 1, 2, 3, 4 } }, { LEFT, { 8, 9, 10, 11, 12 } } },
        { { RIGHT, { 0, 1, 2, 3, 4, 5 } }, { LEFT, { 10, 11, 12, 13, 14, 15 } } },
        { { RIGHT, { 0 } }, { LEFT, { 11 } } },
        { { RIGHT, { 18, 19, 20, 21 } }, { LEFT, { 27, 28, 29, 30 } } },
        { { RIGHT, { 0 } }, { LEFT, { 14 } } },
        { { RIGHT, { 0, 1, 2, 3, 4, 5 } }, { LEFT, { 45, 46, 47, 48, 49, 50 } } },
        { { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8 } }, { LEFT, { 21, 22, 23, 24, 25, 26, 27, 28, 29 } } }
    };

    std::map<Direction, std::vector<int>> mEnemyHurt[ENEMY_TYPE_COUNT] = {
        { { RIGHT, { 78, 79 } }, { LEFT, { 91, 92 } } },
        { { RIGHT, { 80, 81 } }, { LEFT, { 88, 89 } } },
        { { RIGHT, { 60, 61 } }, { LEFT, { 70, 71 } } },
        { { RIGHT, { 44, 45 } }, { LEFT, { 55, 56 } } },
        { { RIGHT, { 36, 37 } }, { LEFT, { 45, 46 } } },
        { { RIGHT, { 168, 169 } }, { LEFT, { 182, 183 } } },
        { { RIGHT, { 450, 451 } }, { LEFT, { 495, 496 } } },
        { { RIGHT, { 126, 127 } }, { LEFT, { 147, 148 } } }
    };

    std::map<Direction, std::vector<int>> mEnemyDeath[ENEMY_TYPE_COUNT] = {
        { { RIGHT, { 104, 105, 106, 107, 108, 109, 110 } }, { LEFT, { 117, 118, 119, 120, 121, 122, 123 } } },
        { { RIGHT, { 96, 97, 98, 99, 100 } }, { LEFT, { 104, 105, 106, 107, 108 } } },
        { { RIGHT, { 80, 81, 82, 83, 84, 85 } }, { LEFT, { 90, 91, 92, 93, 94, 95 } } },
        { { RIGHT, { 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54 } },
          { LEFT,  { 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65 } } },
        { { RIGHT, { 54, 55, 56, 57, 58, 59, 60, 61, 62 } }, { LEFT, { 63, 64, 65, 66, 67, 68, 69, 70, 71 } } },
        { { RIGHT, { 196, 197, 198, 199, 200 } }, { LEFT, { 210, 211, 212, 213, 214 } } },
        { { RIGHT, { 540, 541, 542, 543, 544, 545 } }, { LEFT, { 585, 586, 587, 588, 589, 590 } } },
        { { RIGHT, { 168, 169, 170, 171, 172, 173, 174, 175 } }, { LEFT, { 189, 190, 191, 192, 193, 194, 195, 196 } } }
    };

    Entity *mEnemies[ENEMY_COUNT] = {};
    AIState mEnemyLastState[ENEMY_COUNT];
    bool mEnemyStrikeDone[ENEMY_COUNT];
    int mEnemyHitBySwing[ENEMY_COUNT];

    Entity *mEnemyHitbox = nullptr;
    int mSwingNumber = 0; // goes up every swing, so one swing hits each enemy only once

    Sound mWarningSound    = {};
    Sound mEnemyHitSound   = {};
    Sound mEnemyDeathSound = {};
    Sound mPlayerHurtSound = {};

    void setEnemyAnimation(int i);
    void updateEnemies(float deltaTime);
    void checkSwordHits();

    std::map<Direction, std::vector<int>> mGuardAnimation = {
        { RIGHT, { 83 } },
        { LEFT,  { 103 } },
    };

    std::map<Direction, std::vector<int>> mShieldBubbleAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 } },
    };

    std::map<Direction, std::vector<int>> mShieldBreakAnimation = {
        { RIGHT, { 4, 5, 6, 7, 8, 9, 10, 11 } },
    };

    std::map<Direction, std::vector<int>> mParrySparkAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 } },
    };

    std::map<Direction, std::vector<int>> mStunStarsAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 } },
    };

    Entity *mShieldBubble = nullptr;
    Entity *mShieldBreak = nullptr;
    Entity *mParrySpark = nullptr;
    Entity *mStunStars = nullptr;

    float mParryTimer = 0.0f;
    float mParryCooldown = 0.0f;
    float mShieldBreakTimer = 0.0f;
    float mParrySparkTimer = 0.0f;
    bool  mParryKeyWasDown = false;

    Sound mShieldUpSound = {};
    Sound mParrySound = {};
    Sound mShieldBreakSound = {};

    void startParry();
    void updateParry(float deltaTime);
    void parryEnemy(int i);
    void updateEffects(float deltaTime);


    std::map<Direction, std::vector<int>> mDeathAnimation = {
        { RIGHT, { 200, 201, 202, 203, 204, 205, 206 } },
        { LEFT,  { 220, 221, 222, 223, 224, 225, 226 } },
    };

    std::map<Direction, std::vector<int>> mDeadAnimation = {
        { RIGHT, { 206 } },
        { LEFT,  { 226 } },
    };

    float mDeathTimer = 0.0f;
    Sound mPlayerDeathSound = {};

    void killPlayer();
    void updateDeath(float deltaTime);

    std::map<Direction, std::vector<int>> mSpawnBeamAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 } },
    };

    Entity *mSpawnBeam = nullptr;

    int mWave = 0;
    bool  mWaveRunning = false;
    int mEnemiesToSpawn = 0;
    int mToSpawn[ENEMY_TYPE_COUNT];
    float mSpawnTimer = 0.0f;
    float mWaveBreakTimer = 0.0f;
    float mSpawnBeamTimer = 0.0f;

    Sound mSpawnSound     = {};
    Sound mWaveClearSound = {};

    void spawnEnemy(int type);
    void updateWaves(float deltaTime);

    StagePhase mStagePhase = PHASE_WAVES;

    const StageData *mStage = nullptr;
    float mBannerTimer = 0.0f;

    Entity *mPod = nullptr;

    Entity *mDecorations[MAX_DECORATIONS] = {};
    Entity *mAmbient = nullptr;

    void startStage();

    SceneID mNextScene = NO_SCENE;
    RunState *mRun       = nullptr;

    void loadRun();
    void saveRun();

    Entity *mBoss = nullptr;
    AIState mBossLastState = IDLE;
    int mBossHitBySwing = -1;
    bool mBossCalledHelp = false;
    int mShotsLeft = 0;
    float mShotTimer = 0.0f;
    float mBossTimer = 0.0f;

    std::map<Direction, std::vector<int>> mBoltAnimation = {
        { RIGHT, { 0, 1 } },
    };

    std::map<Direction, std::vector<int>> mBoltBurstAnimation = {
        { RIGHT, { 2, 3, 4, 5, 6 } },
    };

    Entity *mBolts[BOLT_COUNT] = {};
    bool mBoltReflected[BOLT_COUNT];
    int mBoltOwner[BOLT_COUNT];

    // more play-once effects (and the exit glow, which loops)
    std::map<Direction, std::vector<int>> mBeaconPulseAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 } },
    };

    std::map<Direction, std::vector<int>> mExplosionAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18 } },
    };

    std::map<Direction, std::vector<int>> mExitAuraAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 } },
    };

    Entity *mBoltBurst  = nullptr;
    Entity *mBeaconPulse = nullptr;
    Entity *mBossExplosion = nullptr;
    Entity *mExitAura = nullptr;

    float mBoltBurstTimer = 0.0f;
    float mBeaconPulseTimer = 0.0f;
    float mBossExplosionTimer = 0.0f;

    Sound mBeaconSound = {};
    Sound mBossShotSound = {};
    Sound mBossHitSound = {};
    Sound mBossDeathSound = {};
    Sound mPodOpenSound = {};

    bool isClearSpot(Entity *entity, Vector2 position);
    void hurtPlayer(int damage);
    int  swordDamage(Entity *enemy);
    void goodParry(Vector2 sparkPosition);

    void callBoss();
    void spawnBoss();
    void updateBoss(float deltaTime);
    void setBossAnimation();
    void fireBolt(int owner);
    void updateBolts(float deltaTime);
    void damageBoss(int damage);
    void checkBossHits();

    // boss slam
    std::map<Direction, std::vector<int>> mSlamWaveAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 } },
    };

    Entity *mSlamWave = nullptr;
    float mSlamWaveTimer = 0.0f;
    bool mBossSlamming  = false;
    Sound mSlamSound = {};

    void bossSlam();

    // charged heavy
    std::map<Direction, std::vector<int>> mChargeAnimation = {
        { RIGHT, { 132 } },
        { LEFT,  { 152 } },
    };

    std::map<Direction, std::vector<int>> mChargeAuraAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 } },
    };

    Entity *mChargeAura = nullptr;
    float mChargeTimer = 0.0f;
    float mChargeTime = CHARGE_TIME;
    bool mChargeReady = false;
    bool mChargedSwing = false;
    Sound mChargeReadySound = {};

    int mSiphonAmount = 0; // health back per sword hit (Siphon Core upgrade)

    void startCharging();
    void updateCharging(float deltaTime);
    void siphonHeal();

    // light hit bounce off armoured enemies
    std::map<Direction, std::vector<int>> mClangAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 } },
    };

    Entity *mClangSpark = nullptr;
    float mClangTimer = 0.0f;
    Sound mClangSound = {};

    int  mEnemyType[ENEMY_COUNT];

    void damageEnemy(int i, int damage, bool knockback);

    Entity *makeEffect(const char *textureFilepath, Vector2 cellSize, float scale,
                       Vector2 sheetDimensions, std::map<Direction, std::vector<int>> animation,
                       int frameSpeed);
    void playEffect(Entity *effect, Vector2 position, float *timer, float duration);
    void updateOnce(Entity *effect, float *timer, float deltaTime);

    // stats that upgrades change
    int mPlayerSpeed = PLAYER_SPEED;
    float mDamageMultiplier = 1.0f;
    float mParryWindow = PARRY_WINDOW;
    float mCooldownFactor = 1.0f;

    // dash
    std::map<Direction, std::vector<int>> mDashDustAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 } },
    };

    Entity *mDashDust = nullptr;
    float mDashDustTimer = 0.0f;
    float mDashTimer = 0.0f;
    Vector2 mDashDirection = { 1.0f, 0.0f };
    Sound mDashSound = {};

    // special ability
    int mAbility = ABILITY_DASH;
    float mAbilityCooldown = 0.0f;
    float mAbilityCooldownFull = 1.0f;
    bool mAbilityKeyWasDown = false;

    std::map<Direction, std::vector<int>> mStormAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 } },
    };
    std::map<Direction, std::vector<int>> mNovaAnimation = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 } },
    };

    Entity *mStormStrikes[STORM_TARGETS] = {};
    float  mStormTimers[STORM_TARGETS];
    Entity *mNovaBlast  = nullptr;
    float mNovaTimer  = 0.0f;
    Sound mStormSound = {};
    Sound mNovaSound = {};

    void useAbility();
    void castStorm();
    void castNova();

    // upgrade cards
    bool mPickingUpgrade = false;
    int mCardChoices[CARD_COUNT];
    int mCardSelected = 1;
    float mCardTimer = 0.0f;
    bool mLeftKeyWasDown = false;
    bool mRightKeyWasDown = false;
    bool mConfirmKeyWasDown = false;
    Texture2D mCardTexture = {};
    Texture2D mAbilityCardTexture = {};
    Texture2D mIconTexture = {};
    Sound mCardMoveSound = {};

    void startDash();
    void updateDash(float deltaTime);
    void startUpgradePick();
    void updateUpgradePick(float deltaTime);
    void applyUpgrade(int upgrade);
    void drawCentredText(const char *text, float centreX, float y, int size, Color colour);

public:
    static constexpr float TILE_DIMENSION = 24.0f * SPRITE_SCALE;

    Level(Vector2 origin, const char *bgHexCode, const StageData *stage, SceneID nextScene, RunState *run);
    ~Level();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void renderUI() override;
    void shutdown() override;
};

#endif // LEVEL_H
