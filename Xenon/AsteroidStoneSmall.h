#pragma once

#include "Actor.h"

// small stone asteroid
class AsteroidStoneSmall : public Actor
{
public:
    AsteroidStoneSmall(float xPixels, float yPixels, float vxPixelsPerSec = -260.0f, float vyPixelsPerSec = 0.0f);

    void beginPlay() override;
    void update(float dt) override;
    void onCollisionBegin(Actor* other) override;

private:
    int health = 10;

    float vx = -260.0f;
    float vy = 0.0f;
    float w = 32.0f;
    float h = 32.0f;
};
