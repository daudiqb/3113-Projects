#include "TextScene.h"

TextScene::TextScene(Vector2 origin, const char *bgHexCode, const char *title, const char *subtitle,
                     const char *body, const char *prompt, Color titleColour,
                     const char *musicPath, bool loopMusic)
    : Scene{ origin, bgHexCode }, mTitle{ title }, mSubtitle{ subtitle }, mBody{ body },
      mPrompt{ prompt }, mTitleColour{ titleColour }, mMusicPath{ musicPath }, mLoopMusic{ loopMusic }
{}

TextScene::~TextScene() { shutdown(); }

void TextScene::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mGameState.player = nullptr;
    mGameState.map    = nullptr;

    if (mMusicPath != nullptr)
    {
        mGameState.bgm = LoadMusicStream(mMusicPath);
        mGameState.bgm.looping = mLoopMusic;

        SetMusicVolume(mGameState.bgm, MUSIC_VOLUME);
        PlayMusicStream(mGameState.bgm);
    }

    mBlinkTimer = 0.0f;
}

void TextScene::update(float deltaTime)
{
    if (mMusicPath != nullptr) UpdateMusicStream(mGameState.bgm);

    mBlinkTimer += deltaTime;
    if (mBlinkTimer >= BLINK_PERIOD) mBlinkTimer = 0.0f;
}

void TextScene::drawCentredText(const char *text, float y, int size, Color colour)
{
    int width = MeasureText(text, size);
    DrawText(text, static_cast<int>(mOrigin.x) - width / 2, static_cast<int>(y), size, colour);
}

void TextScene::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    drawCentredText(mTitle, TITLE_Y, TITLE_SIZE, mTitleColour);
    drawCentredText(mSubtitle, SUBTITLE_Y, SUBTITLE_SIZE, LIGHTGRAY);

    if (mBody != nullptr) drawCentredText(mBody, BODY_Y, BODY_SIZE, WHITE);
    if (mBlinkTimer < BLINK_PERIOD / 2.0f) drawCentredText(mPrompt, PROMPT_Y, PROMPT_SIZE, YELLOW);
}

void TextScene::shutdown()
{
    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
}