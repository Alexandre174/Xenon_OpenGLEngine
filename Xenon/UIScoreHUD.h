#pragma once

#include "Actor.h"

#include <vector>

class UIFontGlyph;
class UIFontGlyphSmall;

// this actor controlls the HUD, spawns individual actors for each character/glyph and controlls what sprite they are displaying

class UIScoreHUD : public Actor
{
public:
    UIScoreHUD(float xPixels, float yPixels);

    void beginPlay() override;

    void setScore(int v);
    void setHighScore(int v);

    void setLives(int v);
    void setHealth(int current, int max);

private:
    void buildSmallText(const char* text, float x, float y, std::vector<UIFontGlyphSmall*>& out);
    void buildDigits(float x, float y, int digitCount, std::vector<UIFontGlyph*>& out);
    void buildDigitsSmall(float x, float y, int digitCount, std::vector<UIFontGlyphSmall*>& out);

    void writeNumber(std::vector<UIFontGlyph*>& digits, int value);
    void writeNumberSmall(std::vector<UIFontGlyphSmall*>& digits, int value);

    void rebuildLives();
    void updateHealthBar();

private:
    float originX = 16.0f;
    float originY = 16.0f;

    int score = 0;
    int highScore = 0;

    int lives = 3;
    int maxLives = 3;
    int health = 100;
    int maxHealth = 100;

    std::vector<UIFontGlyphSmall*> scoreLabel;
    std::vector<UIFontGlyph*> scoreDigits;

    std::vector<UIFontGlyphSmall*> hiLabel;
    std::vector<UIFontGlyphSmall*> hiDigits;

    std::vector<class UILifeIcon*> lifeIcons;

    class UIPixelRect* healthBorder = nullptr;
    class UIPixelRect* healthBack = nullptr;
    class UIPixelRect* healthFill = nullptr;

    float livesX = 0.0f;
    float livesY = 0.0f;
    float healthX = 0.0f;
    float healthY = 0.0f;
    float healthW = 220.0f;
    float healthH = 14.0f;

    bool builtOnce = false; //for debug
};
