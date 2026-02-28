#pragma once

#include "Actor.h"

// same as UIFontGlyph but for the small text
class UIFontGlyphSmall : public Actor
{
public:
    UIFontGlyphSmall(float xPixels, float yPixels);
    void beginPlay() override;

    void setChar(char c);

private:
    char ch = ' ';
};
