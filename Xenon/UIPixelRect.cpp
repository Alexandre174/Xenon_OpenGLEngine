#include "UIPixelRect.h"

#include <algorithm>

UIPixelRect::UIPixelRect(float xPixels, float yPixels, float wPixels, float hPixels, int frameIndex)
{
    px = xPixels;
    py = yPixels;
    w = std::max(0.0f, wPixels);
    h = std::max(0.0f, hPixels);
    frame = std::max(0, frameIndex);

    setPosition(px, py);
    setRenderLayer(500);
}

void UIPixelRect::beginPlay()
{
    loadSpriteSheet("graphics/UIHealthPixels.bmp", 1, 1, false);
    setStaticFrame(frame);
    setSpriteScale(w, h);
}

void UIPixelRect::setSize(float wPixels, float hPixels)
{
    w = std::max(0.0f, wPixels);
    h = std::max(0.0f, hPixels);
    setSpriteScale(w, h);
}

void UIPixelRect::setColorFrame(int frameIndex)
{
    frame = std::max(0, frameIndex);
    setStaticFrame(frame);
}
