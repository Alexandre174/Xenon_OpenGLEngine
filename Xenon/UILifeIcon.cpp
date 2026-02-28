#include "UILifeIcon.h"

UILifeIcon::UILifeIcon(float xPixels, float yPixels)
{
    px = xPixels;
    py = yPixels;
    setPosition(px, py);
    setRenderLayer(500);
}

void UILifeIcon::beginPlay()
{
    loadSpriteSheet("graphics/PULife.bmp", 32, 32, true);
    setStaticFrame(0);
    setSpriteScale(1.0f);
}
