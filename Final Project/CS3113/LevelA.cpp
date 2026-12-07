#include "LevelA.h"

LevelA::LevelA(Vector2 origin, const char *bgHexCode, RunState *run)
    : Level{ origin, bgHexCode, &CRASH_SITE, LEVEL_B, run }
{}