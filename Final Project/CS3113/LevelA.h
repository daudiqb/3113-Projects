#ifndef LEVELA_H
#define LEVELA_H

#include "Level.h"


const StageData CRASH_SITE = {
    0, "STAGE 1: THE CRASH SITE", "assets/game/music/level_1.ogg", "assets/game/tiles/props/st_pod_cyan.png",

    // props
    4, {
        { "assets/game/tiles/props/p1_rubble_orange.png",   { 53, 11 }, {  7.5f,  7.5f } },
        { "assets/game/tiles/props/p1_rubble_orange.png",   { 53, 11 }, { 17.5f, 11.0f } },
        { "assets/game/tiles/props/p1_cones_orange.png",    { 30, 10 }, { 18.0f,  4.0f } },
        { "assets/game/tiles/props/p1_container_tarp.png",  { 66, 35 }, { 23.0f,  7.5f } }
    },

    { "assets/game/effects/dust_motes.png", { 96.0f, 96.0f }, { 4, 8 }, 32, 3.0f, 10 }, 0, {},

    // waves
    {
        { 4, 0, 0, 0, 0, 0, 0, 0 },
        { 3, 2, 1, 0, 0, 0, 0, 0 },
        { 3, 2, 2, 1, 0, 0, 0, 0 }
    },

    { "MK-7 SIEGE MECHA", "assets/game/characters/mecha.png", { 180.0f, 64.0f }, { 12, 10 },
      { 40.0f, 52.0f }, 4.0f, 400, 150, 8, 10.0f / 8.0f, { 100.0f, 12.0f } },

    { { RIGHT, { 0, 1, 2, 3 } }, { LEFT, { 10, 11, 12, 13 } } },
    { { RIGHT, { 20, 21, 22, 23, 24, 25 } }, { LEFT, { 30, 31, 32, 33, 34, 35 } } },
    { { RIGHT, { 40, 41, 42 } }, { LEFT, { 50, 51, 52 } } },
    { { RIGHT, { 60, 61, 62, 63 } }, { LEFT, { 70, 71, 72, 73 } } },
    { { RIGHT, { 100, 101, 102, 103, 104, 105, 106, 107, 108, 109 } },
      { LEFT,  { 110, 111, 112, 113, 114, 115, 116, 117, 118, 119 } } }
};

class LevelA : public Level
{
public:
    LevelA(Vector2 origin, const char *bgHexCode, RunState *run);
};

#endif // LEVELA_H