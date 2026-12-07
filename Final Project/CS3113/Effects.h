#ifndef EFFECTS_H
#define EFFECTS_H

#include "cs3113.h"

enum EffectType { NO_EFFECT, POWER_ON, POWER_OFF, SCREEN_OFF };

class Effects
{
private:
    float mAlpha;
    float mLineWidth;
    float mGapHeight;
    EffectType mCurrentEffect;
    Vector2 mOrigin;
    Vector2 mMaxWindowDimensions;

    void drawOverlay();

public:
    static constexpr float SOLID = 1.0f,
                           TRANSPARENT = 0.0f,
                           LINE_HEIGHT = 4.0f,
                           LINE_TIME = 0.25f,
                           OPEN_TIME = 0.45f,
                           CLOSE_TIME = 1.1f;

    Effects(Vector2 origin, float windowWidth, float windowHeight);

    void start(EffectType effectType);
    void update(float deltaTime);
    void render();

    EffectType getCurrentEffect() const { return mCurrentEffect; }
};

#endif // EFFECTS_H