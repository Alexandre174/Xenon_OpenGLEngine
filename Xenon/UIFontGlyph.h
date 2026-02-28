#pragma once

#include "Actor.h"

// One character drawn from the bitmap font spritesheet.

class UIFontGlyph : public Actor
{
public:
    UIFontGlyph(float xPixels, float yPixels);

    void beginPlay() override;

    void setChar(char c);
    char getChar() const { return ch; }

private:
    char ch = '0';
};
