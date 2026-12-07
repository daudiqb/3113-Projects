#ifndef TEXTSCENE_H
#define TEXTSCENE_H

#include "Scene.h"

class TextScene : public Scene
{
private:
    const char *mTitle;
    const char *mSubtitle;
    const char *mBody;
    const char *mPrompt;
    Color       mTitleColour;
    const char *mMusicPath;
    bool        mLoopMusic;

    float mBlinkTimer = 0.0f;

    void drawCentredText(const char *text, float y, int size, Color colour);

public:
    static constexpr int   TITLE_SIZE = 64,
                           SUBTITLE_SIZE = 24,
                           BODY_SIZE = 20,
                           PROMPT_SIZE = 24;

    static constexpr float TITLE_Y = 90.0f,
                           SUBTITLE_Y = 175.0f,
                           BODY_Y = 240.0f,
                           PROMPT_Y = 500.0f,
                           BLINK_PERIOD = 1.0f,
                           MUSIC_VOLUME = 0.3f;

    TextScene(Vector2 origin, const char *bgHexCode, const char *title, const char *subtitle,
              const char *body, const char *prompt, Color titleColour,
              const char *musicPath = nullptr, bool loopMusic = true);
    ~TextScene();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // TEXTSCENE_H