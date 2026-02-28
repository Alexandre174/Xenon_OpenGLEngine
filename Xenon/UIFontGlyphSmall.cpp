#include "UIFontGlyphSmall.h"

static int CharToFrame(char c)
{
    const int code = static_cast<unsigned char>(c);
    if (code < 32 || code > 127)
        return 0;

    return code - 32;
}

UIFontGlyphSmall::UIFontGlyphSmall(float xPixels, float yPixels)
{
    setPosition(xPixels, yPixels);
}

void UIFontGlyphSmall::beginPlay()
{
    loadSpriteSheet("graphics/Font8x8.bmp", 8, 8, true);
    setSpriteScale(2.0f);
    setChar(ch);
}


void UIFontGlyphSmall::setChar(char c)
{
    ch = c;
    setStaticFrame(CharToFrame(c));
}
