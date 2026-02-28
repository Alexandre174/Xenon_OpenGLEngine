#include "UIFontGlyph.h"

static int CharToFrame(char c)
{
    const int code = static_cast<unsigned char>(c);
    if (code < 32 || code > 127)
        return 0;

    return code - 32;
}

UIFontGlyph::UIFontGlyph(float xPixels, float yPixels)
{
    setPosition(xPixels, yPixels);
}

void UIFontGlyph::beginPlay()
{

    loadSpriteSheet("graphics/font16x16.bmp", 16, 16, true);

    setSpriteScale(2.0f);

    setChar(ch);
}


void UIFontGlyph::setChar(char c)
{
    ch = c;

    setStaticFrame(CharToFrame(c));
}
