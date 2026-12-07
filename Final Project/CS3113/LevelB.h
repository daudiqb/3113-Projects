#ifndef LEVELB_H
#define LEVELB_H

#include "Level.h"

const StageData FUNGAL_JUNGLE = {
    1, "STAGE 2: THE FUNGAL JUNGLE", "assets/game/music/level_2.ogg", "assets/game/tiles/props/st_pod_green.png",

    // props
    10, {
        { "assets/game/tiles/props/p2_tree_round_big.png",  { 47, 63 }, {  3.0f,  0.9f } },
        { "assets/game/tiles/props/p2_tree_square_big.png", { 53, 60 }, {  9.5f,  0.9f } },
        { "assets/game/tiles/props/p2_tree_round_big.png",  { 47, 63 }, { 17.5f,  0.9f } },
        { "assets/game/tiles/props/p2_tree_square_big.png", { 53, 60 }, { 23.0f,  0.9f } },
        { "assets/game/tiles/props/p2_tree_round_big.png",  { 47, 63 }, {  7.0f, 15.2f } },
        { "assets/game/tiles/props/p2_slime_pool_green.png",{ 56, 42 }, {  7.5f,  7.5f } },
        { "assets/game/tiles/props/p2_bush_round.png",      { 32, 16 }, { 18.0f, 13.5f } },
        { "assets/game/tiles/props/p2_ruins_small.png",     { 27, 26 }, {  2.5f, 12.5f } },
        { "assets/game/tiles/props/p2_flowers_yellow.png",  { 13,  8 }, { 17.5f,  8.0f } },
        { "assets/game/tiles/props/p2_bush_small.png",      { 14, 11 }, { 12.0f, 12.5f } }
    },

    { "assets/game/effects/fireflies.png", { 768.0f, 64.0f }, { 5, 1 }, 5, 1.5f, 4 }, 5,
    { {  7.0f,  3.0f }, { 18.0f,  6.5f }, {  7.0f, 10.5f }, { 18.0f, 13.5f }, { 13.0f,  8.0f } },

    // waves
    {
        { 2, 0, 0, 0, 2, 0, 0, 0 },
        { 2, 0, 1, 0, 2, 1, 0, 0 },
        { 2, 0, 1, 0, 3, 2, 0, 0 }
    },

    { "HIVE WARDEN", "assets/game/characters/shielder.png", { 88.0f, 32.0f }, { 16, 14 },
      { 20.0f, 23.0f }, 6.0f, 500, 140, 10, 5.0f / 10.0f, { 0.0f, -60.0f } },

    { { RIGHT, { 0 } }, { LEFT, { 14 } } },
    { { RIGHT, { 28, 29, 30, 31, 32, 33 } }, { LEFT, { 42, 43, 44, 45, 46, 47 } } },
    { { RIGHT, { 56, 57, 58, 59, 60, 61, 62, 63, 64, 65 } }, { LEFT, { 70, 71, 72, 73, 74, 75, 76, 77, 78, 79 } } },
    { { RIGHT, { 84, 85, 86, 87, 88, 89 } }, { LEFT, { 98, 99, 100, 101, 102, 103 } } },
    { { RIGHT, { 196, 197, 198, 199, 200 } }, { LEFT, { 210, 211, 212, 213, 214 } } }
};

class LevelB : public Level
{
public:
    LevelB(Vector2 origin, const char *bgHexCode, RunState *run);
};

#endif // LEVELB_H