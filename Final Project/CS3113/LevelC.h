#ifndef LEVELC_H
#define LEVELC_H

#include "Level.h"

const StageData CRYSTAL_CAVES = {
    2, "STAGE 3: THE CRYSTAL CAVES", "assets/game/music/level_3.ogg", "assets/game/tiles/props/st_pod_pink.png",

    // props
    10, {
        { "assets/game/tiles/props/st_crystal_cluster.png", { 12,  8 }, {  7.5f,  7.5f } },
        { "assets/game/tiles/props/st_crystal_small.png", {  9,  8 }, { 17.5f,  8.0f } },
        { "assets/game/tiles/props/st_crystal_tiny.png", { 14,  9 }, { 12.0f, 12.5f } },
        { "assets/game/tiles/props/st_rocks_small_row.png", { 63, 10 }, { 17.5f, 11.5f } },
        { "assets/game/tiles/props/st_crystal_cluster.png", { 12,  8 }, {  2.5f,  7.0f } },
        { "assets/game/tiles/props/st_crystal_small.png", {  9,  8 }, { 23.0f,  7.5f } },
        { "assets/game/tiles/props/st_lamp_2.png", { 12, 21 }, {  2.5f, 12.5f } },
        { "assets/game/tiles/props/st_lamp_1.png", { 11, 21 }, { 23.0f, 13.5f } },
        { "assets/game/tiles/props/st_rock_flat_3.png", { 23, 13 }, {  8.0f, 12.5f } },
        { "assets/game/tiles/props/st_crystal_tiny.png", { 14,  9 }, { 18.0f,  4.0f } }
    },

    { "assets/game/effects/crystal_glow.png", { 32.0f, 40.0f }, { 3, 8 }, 24, 3.0f, 10 }, 5,
    { {  7.0f,  4.5f }, { 19.0f,  4.5f }, {  7.0f, 11.5f }, { 19.0f, 11.5f }, { 13.0f, 14.0f } },

    // waves
    {
        { 1, 0, 0, 0, 0, 0, 1, 2 },
        { 1, 0, 1, 1, 0, 0, 2, 2 },
        { 1, 0, 2, 1, 0, 0, 3, 3 }
    },

    { "STORM DRONE", "assets/game/characters/drone_zapper.png", { 98.0f, 76.0f }, { 10, 16 },
      { 28.0f, 33.0f }, 5.0f, 600, 160, 10, 10.0f / 10.0f, { 0.0f, 20.0f } },

    { { RIGHT, { 0, 1, 2, 3, 4, 5, 6, 7 } }, { LEFT, { 16, 17, 18, 19, 20, 21, 22, 23 } } },
    { { RIGHT, { 32, 33, 34, 35, 36 } }, { LEFT, { 48, 49, 50, 51, 52 } } },
    { { RIGHT, { 64, 65, 66, 67, 68 } }, { LEFT, { 80, 81, 82, 83, 84 } } },
    { { RIGHT, { 69, 70, 71, 72, 73, 74 } }, { LEFT, { 85, 86, 87, 88, 89, 90 } } },
    { { RIGHT, { 128, 129, 130, 131, 132, 133, 134, 135, 136, 137 } },
      { LEFT,  { 144, 145, 146, 147, 148, 149, 150, 151, 152, 153 } } }
};

class LevelC : public Level
{
public:
    LevelC(Vector2 origin, const char *bgHexCode, RunState *run);
};

#endif // LEVELC_H