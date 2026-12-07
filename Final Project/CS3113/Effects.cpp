#include "Effects.h"

Effects::Effects(
    Vector2 origin,
    float   windowWidth,
    float   windowHeight
)
    : mAlpha{ TRANSPARENT },
      mLineWidth{ 0.0f },
      mGapHeight{ windowHeight },
      mCurrentEffect{ NO_EFFECT },
      mOrigin{ origin },
      mMaxWindowDimensions{ windowWidth, windowHeight }
{}

void Effects::drawOverlay()
{
    float barHeight = (mMaxWindowDimensions.y - mGapHeight) / 2.0f;

    DrawRectangle(0, 0, mMaxWindowDimensions.x, barHeight, BLACK);
    DrawRectangle(0, mMaxWindowDimensions.y - barHeight, mMaxWindowDimensions.x, barHeight, BLACK);

    DrawRectangle(mOrigin.x - mLineWidth / 2.0f,
                  mOrigin.y - LINE_HEIGHT / 2.0f,
                  mLineWidth,
                  LINE_HEIGHT,
                  Fade(SKYBLUE, mAlpha));
}

void Effects::update(float deltaTime)
{
    switch (mCurrentEffect)
    {
    case POWER_ON:
        if (mLineWidth < mMaxWindowDimensions.x) {
            mLineWidth += mMaxWindowDimensions.x / LINE_TIME * deltaTime;

            if (mLineWidth > mMaxWindowDimensions.x) mLineWidth = mMaxWindowDimensions.x;
        } else {
            mGapHeight += mMaxWindowDimensions.y / OPEN_TIME * deltaTime;
            mAlpha -= deltaTime / OPEN_TIME;

            if (mGapHeight >= mMaxWindowDimensions.y) {
                mGapHeight = mMaxWindowDimensions.y;
                mAlpha = TRANSPARENT;
                mCurrentEffect = NO_EFFECT;
            }
        }
        break;

    case POWER_OFF:
        if (mGapHeight > 0.0f) {
            mGapHeight -= mMaxWindowDimensions.y / CLOSE_TIME * deltaTime;
            mAlpha += deltaTime / CLOSE_TIME;

            if (mGapHeight <= 0.0f) {
                mGapHeight = 0.0f;
                mAlpha = SOLID;
            }
        } else {
            mLineWidth -= mMaxWindowDimensions.x / LINE_TIME * deltaTime;

            if (mLineWidth <= 0.0f) {
                mLineWidth = 0.0f;
                mCurrentEffect = SCREEN_OFF;
            }
        }
        break;

    case SCREEN_OFF:
    case NO_EFFECT:
    default:
        break;
    }
}

void Effects::start(EffectType effectType)
{
    mCurrentEffect = effectType;

    switch (mCurrentEffect) {
    case POWER_ON:
        mGapHeight = 0.0f;
        mLineWidth = 0.0f;
        mAlpha = SOLID;
        break;

    case POWER_OFF:
        mGapHeight = mMaxWindowDimensions.y;
        mLineWidth = mMaxWindowDimensions.x;
        mAlpha = TRANSPARENT;
        break;

    case SCREEN_OFF:
    case NO_EFFECT:
    default:
        break;
    }
}

void Effects::render()
{
    switch (mCurrentEffect) {
    case POWER_ON:
    case POWER_OFF:
    case SCREEN_OFF:
        drawOverlay();
        break;

    case NO_EFFECT:
    default:
        break;
    }
}