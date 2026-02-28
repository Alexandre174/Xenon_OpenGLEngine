#include "UIScoreHUD.h"

#include "UIFontGlyph.h"   
#include "UIFontGlyphSmall.h" 

#include "UILifeIcon.h"
#include "UIPixelRect.h"

#include "Level.h"

#include <algorithm>
#include <string>

UIScoreHUD::UIScoreHUD(float xPixels, float yPixels)
{
    originX = xPixels;
    originY = yPixels;
    setPosition(xPixels, yPixels);
}

void UIScoreHUD::beginPlay()
{
    if (builtOnce)
        return;
    Level* lvl = getLevel();
    if (!lvl)
        return;

    builtOnce = true;

    const float smallW = 16.0f;
    const float smallH = 16.0f;
    const float bigW = 32.0f;
    const float bigH = 32.0f;

    const int digitCount = 10; //score counter digit count

    buildSmallText("Player One", originX, originY, scoreLabel);
    buildDigits(originX, originY + smallH + 2.0f, digitCount, scoreDigits);

    const std::string hiText = "Hi Score";
    const float hiLabelW = static_cast<float>(hiText.size()) * smallW;
    const float hiLabelX = (static_cast<float>(lvl->getViewportWidth()) * 0.5f) - (hiLabelW * 0.5f);

    const float hiDigitsW = static_cast<float>(digitCount) * smallW;
    const float hiDigitsX = (static_cast<float>(lvl->getViewportWidth()) * 0.5f) - (hiDigitsW * 0.5f);

    buildSmallText(hiText.c_str(), hiLabelX, originY, hiLabel);
    buildDigitsSmall(hiDigitsX, originY + smallH + 2.0f, digitCount, hiDigits);

    writeNumber(scoreDigits, score);
    writeNumberSmall(hiDigits, highScore);

    // Lives and health on bottm left
    const float margin = 16.0f;
    const float iconH = 32.0f;
    const float spacing = 8.0f;
    const float border = 2.0f;

    healthX = margin;

    healthY = static_cast<float>(lvl->getViewportHeight()) - margin - healthH - border;

    livesX = margin;
    livesY = healthY - spacing - iconH;


    healthBorder = lvl->spawnActor<UIPixelRect>(healthX - border, healthY - border, healthW + border * 2.0f, healthH + border * 2.0f, 4);
    healthBack = lvl->spawnActor<UIPixelRect>(healthX, healthY, healthW, healthH, 0);
    healthFill = lvl->spawnActor<UIPixelRect>(healthX, healthY, healthW, healthH, 1);

    rebuildLives();
    updateHealthBar();
}

void UIScoreHUD::setScore(int v)
{
    score = std::max(0, v);
    writeNumber(scoreDigits, score);
}

void UIScoreHUD::setHighScore(int v)
{
    highScore = std::max(0, v);
    writeNumberSmall(hiDigits, highScore);
}

void UIScoreHUD::setLives(int v)
{
    v = std::max(0, v);
    if (v == lives)
        return;
    lives = v;
    rebuildLives();
}

void UIScoreHUD::setHealth(int current, int max)
{
    maxHealth = std::max(1, max);
    health = std::max(0, std::min(current, maxHealth));
    updateHealthBar();
}

void UIScoreHUD::buildSmallText(const char* text, float x, float y, std::vector<UIFontGlyphSmall*>& out)
{
    Level* lvl = getLevel();
    if (!lvl)
        return;

    out.clear();
    const float glyphW = 16.0f;

    const std::string s(text ? text : "");
    for (int i = 0; i < static_cast<int>(s.size()); ++i)
    {
        UIFontGlyphSmall* g = lvl->spawnActor<UIFontGlyphSmall>(x + i * glyphW, y);
        if (g)
        {
            g->setChar(s[i]);
            out.push_back(g);
        }
    }
}

void UIScoreHUD::buildDigits(float x, float y, int digitCount, std::vector<UIFontGlyph*>& out)
{
    Level* lvl = getLevel();
    if (!lvl)
        return;

    out.clear();
    const float glyphW = 32.0f;

    for (int i = 0; i < digitCount; ++i)
    {
        UIFontGlyph* g = lvl->spawnActor<UIFontGlyph>(x + i * glyphW, y);
        if (g)
        {
            
            g->setChar(' ');
            out.push_back(g);
        }
    }
}

void UIScoreHUD::buildDigitsSmall(float x, float y, int digitCount, std::vector<UIFontGlyphSmall*>& out)
{
    Level* lvl = getLevel();
    if (!lvl)
        return;

    out.clear();
    const float glyphW = 16.0f;

    for (int i = 0; i < digitCount; ++i)
    {
        UIFontGlyphSmall* g = lvl->spawnActor<UIFontGlyphSmall>(x + i * glyphW, y);
        if (g)
        {
            g->setChar(' ');
            out.push_back(g);
        }
    }
}

void UIScoreHUD::rebuildLives()
{
    Level* lvl = getLevel();
    if (!lvl)
        return;

    for (UILifeIcon* icon : lifeIcons)
        if (icon) icon->destroy();
    lifeIcons.clear();

    const float iconW = 32.0f;
    const float spacing = 6.0f;
    for (int i = 0; i < lives; ++i)
    {
        UILifeIcon* icon = lvl->spawnActor<UILifeIcon>(livesX + i * (iconW + spacing), livesY);
        if (icon)
            lifeIcons.push_back(icon);
    }
}

void UIScoreHUD::updateHealthBar()
{
    if (!healthFill || maxHealth <= 0)
        return;

    const float ratio = static_cast<float>(health) / static_cast<float>(maxHealth);
    const float w = std::max(0.0f, healthW * ratio);

    int frame = 1;
    if (ratio <= 0.30f) frame = 3;   
    else if (ratio <= 0.60f) frame = 2;

    healthFill->setColorFrame(frame);
    healthFill->setSize(w, healthH);
}

void UIScoreHUD::writeNumber(std::vector<UIFontGlyph*>& digits, int value)
{
    if (digits.empty())
        return;

    std::string s = std::to_string(std::max(0, value));
    const int count = static_cast<int>(digits.size());
    if (static_cast<int>(s.size()) < count)
        s = std::string(count - static_cast<int>(s.size()), '0') + s;
    else if (static_cast<int>(s.size()) > count)
        s = s.substr(s.size() - count);

    for (int i = 0; i < count; ++i)
        if (digits[i]) digits[i]->setChar(s[i]);
}

void UIScoreHUD::writeNumberSmall(std::vector<UIFontGlyphSmall*>& digits, int value)
{
    if (digits.empty())
        return;

    std::string s = std::to_string(std::max(0, value));
    const int count = static_cast<int>(digits.size());
    if (static_cast<int>(s.size()) < count)
        s = std::string(count - static_cast<int>(s.size()), '0') + s;
    else if (static_cast<int>(s.size()) > count)
        s = s.substr(s.size() - count);

    for (int i = 0; i < count; ++i)
        if (digits[i]) digits[i]->setChar(s[i]);
}
