#include "LevelC.h"

LevelC::LevelC(Vector2 origin, const char *bgHexCode, RunState *run)
    : Level{ origin, bgHexCode, &CRYSTAL_CAVES, WIN, run }
{}