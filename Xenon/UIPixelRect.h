#pragma once

#include "Actor.h"

// square actor to draw solid color from a single pixel, used for the player life bar

class UIPixelRect : public Actor
{
public:

    UIPixelRect(float xPixels, float yPixels, float wPixels, float hPixels, int frameIndex);

    void beginPlay() override;

    void setSize(float wPixels, float hPixels);
    void setColorFrame(int frameIndex);

private:
    float px = 0.0f;
    float py = 0.0f;
    float w = 1.0f;
    float h = 1.0f;
    int frame = 0;
};
