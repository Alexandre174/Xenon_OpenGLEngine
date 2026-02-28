#pragma once

#include "Actor.h"

// Metal asteroid
class AsteroidMetal : public Actor
{
public:
    // sizePixels must be 32, 64 or 96 for small medium and large
    AsteroidMetal(float xPixels, float yPixels, float vxPixelsPerSec = -260.0f, float vyPixelsPerSec = 0.0f, int sizePixels = 64);

    void beginPlay() override;
    void update(float dt) override;
    void onCollisionBegin(Actor* other) override;

private:
    float vx = -260.0f;
    float vy = 0.0f;
    int sizePx = 64;
    float w = 64.0f;
    float h = 64.0f;
};
